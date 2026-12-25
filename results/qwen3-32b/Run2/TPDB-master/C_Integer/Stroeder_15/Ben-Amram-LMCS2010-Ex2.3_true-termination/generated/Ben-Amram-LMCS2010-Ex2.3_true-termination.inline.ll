; ModuleID = '/lustre/work/purandare/negarfathi/Nexus_Final_Queue_State/Qwen_Run2/results_Nexus/Qwen3-32B/Run2/TPDB-master/C_Integer/Stroeder_15/Ben-Amram-LMCS2010-Ex2.3_true-termination/generated/Ben-Amram-LMCS2010-Ex2.3_true-termination.inline.bc'
source_filename = "/lustre/work/purandare/negarfathi/Nexus_Final_Queue_State/Qwen_Run2/results_Nexus/Qwen3-32B/Run2/TPDB-master/C_Integer/Stroeder_15/Ben-Amram-LMCS2010-Ex2.3_true-termination/generated/Ben-Amram-LMCS2010-Ex2.3_true-termination.inline.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; Function Attrs: noinline nounwind uwtable
define dso_local i32 @main() #0 {
  %1 = alloca i32, align 4
  %2 = alloca i32, align 4
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  %5 = call i32 @__VERIFIER_nondet_int()
  store i32 %5, ptr %2, align 4
  %6 = call i32 @__VERIFIER_nondet_int()
  store i32 %6, ptr %3, align 4
  %7 = call i32 @__VERIFIER_nondet_int()
  store i32 %7, ptr %4, align 4
  br label %8

8:                                                ; preds = %34, %0
  %9 = load i32, ptr %2, align 4
  %10 = icmp sgt i32 %9, 0
  br i1 %10, label %11, label %17

11:                                               ; preds = %8
  %12 = load i32, ptr %3, align 4
  %13 = icmp sgt i32 %12, 0
  br i1 %13, label %14, label %17

14:                                               ; preds = %11
  %15 = load i32, ptr %4, align 4
  %16 = icmp sgt i32 %15, 0
  br label %17

17:                                               ; preds = %14, %11, %8
  %18 = phi i1 [ false, %11 ], [ false, %8 ], [ %16, %14 ]
  br i1 %18, label %19, label %35

19:                                               ; preds = %17
  call void asm sideeffect "# NEXUS_SOURCE_LOOP_ID_1_PARENT_0", "~{memory},~{dirflag},~{fpsr},~{flags}"() #2, !srcloc !6
  %20 = load i32, ptr %3, align 4
  %21 = load i32, ptr %2, align 4
  %22 = icmp sgt i32 %20, %21
  br i1 %22, label %23, label %28

23:                                               ; preds = %19
  %24 = load i32, ptr %4, align 4
  store i32 %24, ptr %3, align 4
  %25 = call i32 @__VERIFIER_nondet_int()
  store i32 %25, ptr %2, align 4
  %26 = load i32, ptr %2, align 4
  %27 = sub nsw i32 %26, 1
  store i32 %27, ptr %4, align 4
  br label %34

28:                                               ; preds = %19
  %29 = load i32, ptr %4, align 4
  %30 = sub nsw i32 %29, 1
  store i32 %30, ptr %4, align 4
  %31 = call i32 @__VERIFIER_nondet_int()
  store i32 %31, ptr %2, align 4
  %32 = load i32, ptr %2, align 4
  %33 = sub nsw i32 %32, 1
  store i32 %33, ptr %3, align 4
  br label %34

34:                                               ; preds = %28, %23
  br label %8, !llvm.loop !7

35:                                               ; preds = %17
  call void asm sideeffect "# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE", "~{memory},~{dirflag},~{fpsr},~{flags}"() #2, !srcloc !9
  ret i32 0
}

declare i32 @__VERIFIER_nondet_int() #1

attributes #0 = { noinline nounwind uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #2 = { nounwind }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"clang version 18.1.4"}
!6 = !{i64 459}
!7 = distinct !{!7, !8}
!8 = !{!"llvm.loop.mustprogress"}
!9 = !{i64 684}
