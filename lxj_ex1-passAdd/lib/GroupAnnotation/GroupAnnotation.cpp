#include "mlir/Pass/Pass.h" // 这个一定要加，否则会报错
#include "GroupAnnotation/Passes.h" // 这个也一定要加


#include "mlir/Dialect/Tensor/IR/Tensor.h"
#include "mlir/Dialect/Linalg/IR/Linalg.h"

#include "GroupAnnotation/Passes.h.inc"

using namespace mlir;
using namespace llvm;

namespace {
// 1. Linalg Op 是 MPU Op
// 2. Tensor切片Op是标准内存布局且未被降维，并且只要不是Tensor切片只被使用一次
// 并且使用者是InsertSliceOp，那这个Op属于搬运类Op，不能被认为是Mpu Op
// ps：如果这个Tensor切片被多个使用，编译器宁多无缺，认为是Mpu Op
// 3. TransposeOp 不参与实际的计算，只是内存布局的变换，不认为是Mpu Op
// 4. GenericOp 除过topk sort,其余都可以算作是Mpu Op
static bool isMpuOp(mlir::Operation *op) {
  bool isMpuOp = false;
  if (isa<linalg::LinalgOp>(op)) {
    isMpuOp = true;
  }

  if (auto extraceSliceOp = dyn_cast<tensor::ExtractSliceOp>(op)) {
    auto encoding = mlir::dyn_cast<mlir::RankedTensorType>(
                          extraceSliceOp.getSource().getType()).getEncoding();
    if(!encoding && !extraceSliceOp.getDroppedDims().any()) {
      if (!(extraceSliceOp->hasOneUse() && isa<tensor::InsertSliceOp>(extraceSliceOp->use_begin()->getOwner()))) {
        isMpuOp = true;
      }
    } 
  }

  if (auto transposeOp = dyn_cast<linalg::TransposeOp>(op)) {
    isMpuOp = true;
  }

  if (auto genericOp = dyn_cast<linalg::GenericOp>(op)) {
    if (auto libCallAttr = genericOp.getLibraryCallAttr()) {
      auto libCallName = libCallAttr.getValue();
      if (libCallName == "linalg_topk" ||
          libCallName == "linalg_sort") {
            isMpuOp = false;
          }
    }
  }
  return isMpuOp;
}

struct GroupAnnotation : public GroupAnnotationBase<GroupAnnotation> {
    static int64_t groupId;

    bool isConv2d(mlir::Operation* op) {
      if (auto genericOp = dyn_cast<linalg::GenericOp>(op)) {
        if (auto libCallAttr = genericOp.getLibraryCallAttr()) {
          auto libCallName = libCallAttr.getValue();
          return libCallName == "linalg_conv2d_nchw_chwf";
        }
      }
    }

    void markAsGrouped(mlir::Operation *op, int64_t groupId) {
      OpBuilder builder(op);
      op->setAttr("group_id", builder.getI64IntegerAttr(groupId));
    }

    int64_t getGroupId(mlir::Operation *currentOp) {
        Operation *prevOp = currentOp->getPrevNode();
        while (prevOp && !isMpuOp(prevOp)) {
            if (isa<tensor::EmptyOp>(prevOp) || isa<tensor::ExpandShapeOp>(prevOp) ||
                prevOp->getName().getStringRef().starts_with("arith")) {
                prevOp = prevOp->getPrevNode();
            } else
                break;
        } // while end

        if (prevOp != nullptr && isMpuOp(prevOp) && prevOp->hasAttr("group_id") && !isConv2d(prevOp) &&
            !isConv2d(currentOp)) {
            groupId = dyn_cast<IntegerAttr>(prevOp->getAttr("group_id")).getInt();
        } else {
          ++groupId;
        }
        return groupId;
    }

    void runOnOperation() override {
        mlir::ModuleOp moduleOp = getOperation();
        moduleOp->walk([&](mlir::Operation *op) {
            if (isMpuOp(op)) {
                markAsGrouped(op, getGroupId(op));
            }
        });
    }
};

int64_t GroupAnnotation::groupId = 1;
}


std::unique_ptr<Pass> mlir::createGroupAnnotationPass() {
  return std::make_unique<GroupAnnotation>();
}
