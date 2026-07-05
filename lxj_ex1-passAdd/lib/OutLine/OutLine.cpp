#include "mlir/Pass/Pass.h" // 这个一定要加，否则会报错
#include "OutLine/Passes.h" // 这个也一定要加


#include "mlir/Dialect/Tensor/IR/Tensor.h"
#include "mlir/Dialect/Linalg/IR/Linalg.h"

#include "OutLine/Passes.h.inc"

using namespace mlir;
using namespace llvm;

namespace {


struct OutLine : public OutLineBase<OutLine> {
    void runOnOperation() override {

    }
};
}

std::unique_ptr<Pass>mlir::createOutLinePass() {
  return std::make_unique<OutLine>();
}
