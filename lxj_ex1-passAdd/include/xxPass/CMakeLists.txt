set(LLVM_TARGET_DEFINITIONS xxPass.td)

mlir_tablegen(xxPass.h.inc -gen-pass-decls -name AAA)
add_public_tablegen_target(MLIRxxPassInGen)