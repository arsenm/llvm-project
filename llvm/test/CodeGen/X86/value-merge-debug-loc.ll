; RUN: llc -mtriple=i686-- -mattr=-cmov -stop-after=finalize-isel -o - %s | FileCheck %s

; The PHI created when expanding a select keeps the debug location of the
; select.

; CHECK: ![[LOC:[0-9]+]] = !DILocation(line: 3,
; CHECK-LABEL: name: select_dbg
; CHECK: PHI %{{[0-9]+}}, %bb.{{[0-9]+}}, %{{[0-9]+}}, %bb.{{[0-9]+}}, debug-location ![[LOC]]

define i32 @select_dbg(i1 %c, i32 %a, i32 %b) nounwind !dbg !4 {
  %r = select i1 %c, i32 %a, i32 %b, !dbg !7
  ret i32 %r, !dbg !8
}

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!2, !3}

!0 = distinct !DICompileUnit(language: DW_LANG_C99, file: !1, producer: "clang", isOptimized: true, runtimeVersion: 0, emissionKind: LineTablesOnly)
!1 = !DIFile(filename: "t.c", directory: "/")
!2 = !{i32 2, !"Dwarf Version", i32 4}
!3 = !{i32 2, !"Debug Info Version", i32 3}
!4 = distinct !DISubprogram(name: "select_dbg", scope: !1, file: !1, line: 1, type: !5, scopeLine: 1, flags: DIFlagPrototyped, spFlags: DISPFlagDefinition | DISPFlagOptimized, unit: !0)
!5 = !DISubroutineType(types: !6)
!6 = !{}
!7 = !DILocation(line: 3, column: 5, scope: !4)
!8 = !DILocation(line: 4, column: 3, scope: !4)
