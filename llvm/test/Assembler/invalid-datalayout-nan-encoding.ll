; RUN: not llvm-as < %s 2>&1 | FileCheck %s

target datalayout = "Nx"
; CHECK: unknown NaN encoding 'x'
