; Check the NaN encoding of MIPS datalayouts. Releases before 6 use the legacy
; encoding, where the most significant significand bit is set for signaling
; NaNs.

; RUN: split-file %s %t
; RUN: llc -mtriple=mipsel-linux-gnu -stop-after=finalize-isel %t/none.ll -o - | FileCheck %s --check-prefix=LEGACY
; RUN: llc -mtriple=mips64-linux-gnu -stop-after=finalize-isel %t/none.ll -o - | FileCheck %s --check-prefix=LEGACY
; RUN: llc -mtriple=mipsisa32r6el-linux-gnu -stop-after=finalize-isel %t/none.ll -o - | FileCheck %s --check-prefix=NAN2008
; RUN: llc -mtriple=mipsel-linux-gnu -stop-after=finalize-isel %t/signaling.ll -o - | FileCheck %s --check-prefix=LEGACY

; FIXME: A NaN encoding that differs from the triple's default is rejected by
; the TargetMachine datalayout verification.
; RUN: not --crash llc -mtriple=mipsel-linux-gnu -filetype=null %t/quiet.ll 2>&1 | FileCheck %s --check-prefix=MISMATCH

; LEGACY: target datalayout = "{{[^"]*}}-Ns"{{$}}
; NAN2008: target datalayout = "{{[^"]*}}-S64"{{$}}
; MISMATCH: Can't create a MachineFunction using a Module with a Target-incompatible DataLayout attached

;--- none.ll
define void @f() {
  ret void
}

;--- signaling.ll
target datalayout = "e-m:m-p:32:32-i8:8:32-i16:16:32-i64:64-n32-S64-Ns"

define void @f() {
  ret void
}

;--- quiet.ll
target datalayout = "e-m:m-p:32:32-i8:8:32-i16:16:32-i64:64-n32-S64"

define void @f() {
  ret void
}
