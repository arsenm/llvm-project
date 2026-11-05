; RUN: llvm-as < %s | llvm-dis | FileCheck %s
; RUN: llvm-as < %s | llvm-dis | llvm-as | llvm-dis | FileCheck %s
; RUN: opt -S -passes=instsimplify < %s | FileCheck %s --check-prefix=BITS

; NaN literals use the datalayout's NaN encoding. With Ns, a set most
; significant significand bit marks a signaling NaN.
target datalayout = "Ns"

; CHECK: @qnan = global float +qnan{{$}}
@qnan = global float f0x7FBFFFFF
; CHECK: @neg_qnan = global float -qnan{{$}}
@neg_qnan = global float f0xFFBFFFFF
; CHECK: @snan_no_payload = global float +snan(0x0){{$}}
@snan_no_payload = global float f0x7FC00000
; CHECK: @snan = global float +snan(0x1){{$}}
@snan = global float f0x7FC00001
; CHECK: @qnan_payload = global float +nan(0x1){{$}}
@qnan_payload = global float f0x7F800001
; CHECK: @half_qnan = global half +qnan{{$}}
@half_qnan = global half f0x7DFF
; CHECK: @double_qnan = global double +qnan{{$}}
@double_qnan = global double f0x7FF7FFFFFFFFFFFF

; BITS-LABEL: define void @literal_bits(
; BITS-NEXT: store i32 2143289343, ptr %p, align 4{{$}}
; BITS-NEXT: store i32 2143289344, ptr %p, align 4{{$}}
; BITS-NEXT: store i32 2143289345, ptr %p, align 4{{$}}
; BITS-NEXT: store i32 2139095041, ptr %p, align 4{{$}}
; BITS-NEXT: store i32 -4194305, ptr %p, align 4{{$}}
; BITS-NEXT: ret void{{$}}
define void @literal_bits(ptr %p) {
  store i32 bitcast (float +qnan to i32), ptr %p
  store i32 bitcast (float +snan(0x0) to i32), ptr %p
  store i32 bitcast (float +snan(0x1) to i32), ptr %p
  store i32 bitcast (float +nan(0x1) to i32), ptr %p
  store i32 bitcast (float -qnan to i32), ptr %p
  ret void
}
