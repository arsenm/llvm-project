; RUN: llvm-as < %s | llvm-dis | FileCheck %s
; RUN: opt -S < %s | FileCheck %s

; CHECK: target datalayout = "e-m:m-p:32:32-i8:8:32-i16:16:32-i64:64-n32-S64-Ns"{{$}}
target datalayout = "e-m:m-p:32:32-i8:8:32-i16:16:32-i64:64-n32-S64-Ns"
