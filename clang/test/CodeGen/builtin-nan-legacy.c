// RUN: %clang -target mipsel-unknown-linux -mnan=legacy -emit-llvm -S %s -o - | FileCheck %s
// CHECK: float +snan(0x200000), float +snan(0x3FFFFF)
// CHECK: double +snan(0x4000000000000), double +qnan

// __builtin_nan() creates a legacy QNAN double with an empty payload (the
// first bit of the significand is clear to indicate quiet, so the second bit
// of the payload is set to maintain NAN-ness). Truncating it keeps it quiet,
// and truncating the SNAN from __builtin_nans() quiets it to the default quiet
// NaN. NaN constants are printed with the IEEE 754-2008 interpretation.

float f[] = {
  __builtin_nan(""),
  __builtin_nans(""),
};

double d[] = {
  __builtin_nan(""),
  __builtin_nans(""),
};
