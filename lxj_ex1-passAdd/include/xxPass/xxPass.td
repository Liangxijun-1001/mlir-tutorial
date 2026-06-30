#ifndef XX_PASS
#define XX_PASS

include "mlir/Pass/PassBase.td"

def LxjTest : Pass<"lxj-test-pass", "mlir::ModuleOp"> {
  let summary = "test pass";
  let constructor = "mlir::createLxjTestPass()";
}


#endif // XX_PASS