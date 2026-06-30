add_mlir_dialect_library(MLIRLXJTransforms
  lxjTestPasses.cpp

  DEPENDS
  MLIRxxPassInGen

  LINK_LIBS PUBLIC
  MLIRAffineDialect
  MLIRArithDialect
  MLIRAffineUtils
  MLIRFuncDialect
  MLIRFuncTransforms
  MLIRIR
  MLIRLLVMDialect
  MLIRMemRefDialect
  MLIRPass
  MLIRTransformUtils
  )
