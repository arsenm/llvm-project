// RUN: %clang_cc1 -std=c23 -verify -triple mipsel-linux-gnu %s
// RUN: %clang_cc1 -std=c23 -verify -triple mipsel-linux-gnu -fexperimental-new-constant-interpreter %s
// RUN: %clang_cc1 -std=c23 -verify -triple mipsisa32r6el-linux-gnu %s
// RUN: %clang_cc1 -std=c23 -verify -triple mipsisa32r6el-linux-gnu -fexperimental-new-constant-interpreter %s

// Quiet and signaling NaNs are classified the same way regardless of how the
// target encodes them. Pre-R6 MIPS uses the legacy NaN encoding.

_Static_assert(!__builtin_issignaling(__builtin_nanf("")), "");
_Static_assert(__builtin_issignaling(__builtin_nansf("")), "");
_Static_assert(!__builtin_issignaling(__builtin_nan("1")), "");
_Static_assert(__builtin_issignaling(__builtin_nans("1")), "");

_Static_assert(__builtin_isfpclass(__builtin_nanf(""), 2 /* qnan */), "");
_Static_assert(!__builtin_isfpclass(__builtin_nanf(""), 1 /* snan */), "");
_Static_assert(__builtin_isfpclass(__builtin_nans(""), 1 /* snan */), "");
_Static_assert(!__builtin_isfpclass(__builtin_nans(""), 2 /* qnan */), "");

void narrowing(void) {
  // A quiet NaN may change type, a signaling NaN must keep its type.
  constexpr float f0 = __builtin_nan("1");
  constexpr float f1 = __builtin_nans("1"); // expected-error {{constexpr initializer evaluates to nan which is not exactly representable in type 'const float'}}
  constexpr double d0 = __builtin_nanf("1");
  constexpr double d1 = __builtin_nansf("1"); // expected-error {{constexpr initializer evaluates to nan which is not exactly representable in type 'const double'}}
  constexpr double d2 = __builtin_nans("1");
}
