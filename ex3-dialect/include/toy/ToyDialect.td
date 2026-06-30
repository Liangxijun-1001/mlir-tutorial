#ifndef TOY_DIALECT_TD
#define TOY_DIALECT_TD

include "mlir/IR/OpBase.td"

def ToyDialect : Dialect {
  let name = "toy"; // Dialect名字
  let cppNamespace = "::toy"; // cpp 命名空间
  let summary = "Toy Dialect";
}

#endif
