// RUN: %clang_cc1 -triple mipsel-linux-gnu -emit-llvm -o - %s | FileCheck %s --check-prefix=LEGACY
// RUN: %clang_cc1 -triple mipsel-linux-gnu -fexperimental-new-constant-interpreter -emit-llvm -o - %s | FileCheck %s --check-prefix=LEGACY
// RUN: %clang_cc1 -triple mipsisa32r6el-linux-gnu -emit-llvm -o - %s | FileCheck %s --check-prefix=NAN2008
// RUN: %clang_cc1 -triple mipsisa32r6el-linux-gnu -fexperimental-new-constant-interpreter -emit-llvm -o - %s | FileCheck %s --check-prefix=NAN2008

// Check that constant evaluation of floating-point operations produces quiet
// NaNs for the target's NaN encoding. Pre-R6 MIPS uses the legacy encoding,
// where the most significant significand bit is clear for quiet NaNs. NaN
// constants are printed with the IEEE 754-2008 interpretation.

// LEGACY: @add_qnan = global float +snan(0x200000), align 4{{$}}
// NAN2008: @add_qnan = global float +qnan, align 4{{$}}
float add_qnan = __builtin_nanf("") + 1.0f;

// LEGACY: @add_snan = global float +snan(0x3FFFFF), align 4{{$}}
// NAN2008: @add_snan = global float +nan(0x200000), align 4{{$}}
float add_snan = __builtin_nansf("") + 1.0f;

// LEGACY: @trunc_qnan = global float +snan(0x200000), align 4{{$}}
// NAN2008: @trunc_qnan = global float +qnan, align 4{{$}}
float trunc_qnan = (float)__builtin_nan("");

// LEGACY: @ext_snan = global double +snan(0x7FFFFFFFFFFFF), align 8{{$}}
// NAN2008: @ext_snan = global double +nan(0x4000000000000), align 8{{$}}
double ext_snan = (double)__builtin_nansf("");

// LEGACY: @fmin_qnan = global float 1.000000e+00, align 4{{$}}
// NAN2008: @fmin_qnan = global float 1.000000e+00, align 4{{$}}
float fmin_qnan = __builtin_fminf(__builtin_nanf(""), 1.0f);

// LEGACY: @fmin_snan = global float +snan(0x3FFFFF), align 4{{$}}
// NAN2008: @fmin_snan = global float +nan(0x200000), align 4{{$}}
float fmin_snan = __builtin_fminf(__builtin_nansf(""), 1.0f);

// LEGACY: @fmaximum_num_qnan = global float 1.000000e+00, align 4{{$}}
// NAN2008: @fmaximum_num_qnan = global float 1.000000e+00, align 4{{$}}
float fmaximum_num_qnan = __builtin_fmaximum_numf(__builtin_nanf(""), 1.0f);
