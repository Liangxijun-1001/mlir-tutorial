get_property(dialect_libs GLOBAL PROPERTY MLIR_DIALECT_LIBS)
get_property(conversion_libs GLOBAL PROPERTY MLIR_CONVERSION_LIBS)
set(LIBS
        ${dialect_libs}
        ${conversion_libs}
        MLIROptLib
)
add_llvm_executable(lxj-opt lxj-opt.cpp)

llvm_update_compile_flags(lxj-opt)

target_link_libraries(lxj-opt PRIVATE ${LIBS})

mlir_check_all_link_libraries(lxj-opt)