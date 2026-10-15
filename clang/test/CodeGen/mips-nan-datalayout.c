// REQUIRES: mips-registered-target

// Check that the NaN encoding selected by -mnan reaches the datalayout, and
// that code generation succeeds when it matches the target triple's default.

// RUN: %clang --target=mipsel-linux-gnu -mnan=legacy -S -emit-llvm %s -o - | FileCheck %s --check-prefix=LEGACY
// RUN: %clang --target=mipsel-linux-gnu -mnan=2008 -S -emit-llvm %s -o - | FileCheck %s --check-prefix=NAN2008
// RUN: %clang --target=mipsisa32r6el-linux-gnu -S -emit-llvm %s -o - | FileCheck %s --check-prefix=NAN2008
// RUN: %clang --target=mipsel-linux-gnu -mnan=legacy -c %s -o /dev/null
// RUN: %clang --target=mipsisa32r6el-linux-gnu -c %s -o /dev/null

// FIXME: An encoding that differs from the triple's default is rejected by the
// TargetMachine datalayout verification.
// RUN: not %clang_cc1 -triple mipsel-linux-gnu -target-feature +nan2008 -emit-obj %s -o /dev/null 2>&1 | FileCheck %s --check-prefix=MISMATCH

// LEGACY: target datalayout = "{{[^"]*}}-Ns"{{$}}
// NAN2008: target datalayout = "{{[^"]*}}-S64"{{$}}
// MISMATCH: Target-incompatible DataLayout

void f(void) {}
