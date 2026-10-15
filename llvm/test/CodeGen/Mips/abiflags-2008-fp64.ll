;; When we compile object with "-flto", the info of "-mfp32/-mfpxx/-mfp64"
;; will be missing in the result IR file.
;; Thus the asm/obj files will have wrong format.
;; With D140270 we extract these info from the first function,
;; and set it for the whole compile unit. The NaN encoding comes from the
;; datalayout.
; RUN: llc %s -o - | FileCheck %s

target triple = "mipsel-unknown-linux-gnu"

define dso_local void @test() #0 {
  ret void
}

attributes #0 = { "target-cpu"="mips32r2" "target-features"="+fp64,+mips32r2" }


; CHECK: .nan    legacy
; CHECK: .module fp=64
