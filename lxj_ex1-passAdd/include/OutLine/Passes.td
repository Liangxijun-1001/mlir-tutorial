#ifndef OUTLINE_PASSES
#define OUTLINE_PASSES

include "mlir/Pass/PassBase.td"

def OutLine : Pass<"outline", "mlir::ModuleOp"> {
  let summary = "outline pass";
  let constructor = "mlir::createOutLinePass()";
}

#endif // OUTLINE_PASSES