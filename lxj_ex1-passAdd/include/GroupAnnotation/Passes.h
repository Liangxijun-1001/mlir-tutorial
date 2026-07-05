#pragma once

#include "mlir/Pass/Pass.h"
#include "mlir/IR/BuiltinOps.h"
#include <memory>

namespace mlir {

std::unique_ptr<mlir::Pass> createGroupAnnotationPass();   // 这个函数一定要写在 GEN_PASS_CLASSES等宏的前面
                                                           // 否则会提示mlir中不存在createGroupAnnotationPass函数
} // namespace mlir

#define GEN_PASS_CLASSES   // 这里很重要，一定要写这个
#define GEN_PASS_REGISTRATION
#include "GroupAnnotation/Passes.h.inc"


