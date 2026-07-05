#ifndef GROUPANNOTATION_PASSES
#define GROUPANNOTATION_PASSES

include "mlir/Pass/PassBase.td"

def GroupAnnotation : Pass<"group-annotation", "mlir::ModuleOp"> {
  let summary = "group annotation pass";
  let constructor = "mlir::createGroupAnnotationPass()";
}

#endif // GROUPANNOTATION_PASSES