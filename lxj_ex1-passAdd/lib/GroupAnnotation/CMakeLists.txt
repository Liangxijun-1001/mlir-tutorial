add_mlir_dialect_library(MLIRGroupAnnotationTransforms
  GroupAnnotation.cpp

  DEPENDS
  MLIRGroupAnnotationInGen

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