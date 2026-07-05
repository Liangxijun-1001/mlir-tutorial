#include "mlir/IR/AsmState.h"
#include "mlir/IR/BuiltinOps.h"
#include "mlir/IR/MLIRContext.h"
#include "mlir/Parser/Parser.h"
#include "mlir/Support/FileUtilities.h"


#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Dialect/Tensor/IR/Tensor.h"
#include "mlir/Dialect/Linalg/IR/Linalg.h"
#include "llvm/Support/raw_ostream.h"

#include "mlir/IR/OpDefinition.h"

using namespace mlir;

// void collectInputsOutputs(ArrayRef<Operation *> ops, SmallVector<Value> &inputs, SmallVector<Value> &outputs) {
//   // SetVector既保证自动去重，又保证顺序不变
//   SetVector<Value> inputSet, outputSet;

//   // DenseSet只保证自动去重，不保证顺序不变
//   DenseSet<Operation*> opSet(ops.begin(), ops.end());

//   for (Operation *op : ops) {
//     for (Value operand : op->getOperands()) {
//     }

//     for (Value result : op->getResults()) {
//       for (auto &use : result.getUses()) {
//         Operation *userOp = use.getOwner();
//         if (!opSet.contains(userOp)) {
//           outputSet.insert(result);
//           break;
//         }
//       }
//     }
//   }
// }

// func::FuncOp createOutlinedFunction(ArrayRef<Operation *> ops, ModuleOp module, func::FuncOp parentFunc) {
//   OpBuilder builder(module.getBodyRegion());


//   // inputTypes & resultTypes & visibility
//   SmallVector<Type> inputTypes, outputTypes;
//   SmallVector<Value> inputs, outputs;
  
//   collectInputsOutputs(ops, inputs, outputs); 
  
//   FunctionType funcType = builder.getFunctionType(inputTypes, resultTypes);

//   auto outlinedFunc = builder.create<func::FuncOp>(module->getLoc(), 
//   "mpu_kernel" + std::string("_") + parentFunc.getSymName().str() +"_",
//   funcType,
//   visibility,
//   nullptr,
//   nullptr
// )
// }

int main(int argc, char ** argv) {
  MLIRContext ctx;
  // 首先，注册需要的 dialect
  // 加载func Dialect是为了识别函数体， 加载aith Dialect是为了提供基础算术操作，
  // 否则Parser都不认识Op
  ctx.loadDialect<func::FuncDialect, arith::ArithDialect, tensor::TensorDialect, linalg::LinalgDialect>();
  // 读入dialect
  auto src = parseSourceFile<ModuleOp>(argv[1], &ctx);

  mlir::ModuleOp module = *src;
  //llvm::outs() << module.getOperationName() << "\n";

  for (auto &func : module.getBody()->getOperations()) { // 返回IR中第一个IR函数的操作 func.func
    if (auto f = dyn_cast<func::FuncOp>(func)) { // 将操作转换为FuncOp节点
      //llvm::outs() << f.getName() << "\n"; // 返回函数名称
      // lambda参数可以是Operation 或者具体某个类型，但是参数个数只能为1
      
      // 遍历所有op
      f->walk([&] (Operation* op) {
        llvm::outs() << "遍历的节点是：" << op->getName() << "\n";
        for (auto operand : op->getOperands()) {
          if (operand.getDefiningOp()) {}
            //llvm::outs() << op->getName() << "的DefiningOp节点是：" << operand.getDefiningOp()->getName() << "\n";
        }
      });
      // // 遍历arith::AddIOp
      // f->walk([&] (arith::AddIOp op) {
      //   llvm::outs() << "---" << op.getOperationName() << "\n";
      // });
      // // 遍历func::FuncOp
      // f.walk([&] (func::FuncOp op) {
      //   llvm::outs() << "&&&" << op->getName() << "\n";
      // });
    }
  }

  // 输出dialect
  //src->print(llvm::outs());
  // 简单的输出，在 debug 的时候常用
  //src->dump();
  return 0;
}