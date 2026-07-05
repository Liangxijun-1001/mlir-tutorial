add_mlir_dialect_library(MLIROutLineTransforms
  OutLine.cpp

  DEPENDS
  MLIROutLineInGen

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