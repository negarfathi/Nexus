; ModuleID = '/lustre/work/purandare/negarfathi/Nexus_Final_Queue_State/Qwen_Run3/results_Nexus/Qwen3-32B/Run3/TPDB-master/Complexity_C_Integer/Lommen_22/twn14/generated/twn14.inline.bc'
source_filename = "/lustre/work/purandare/negarfathi/Nexus_Final_Queue_State/Qwen_Run3/results_Nexus/Qwen3-32B/Run3/TPDB-master/Complexity_C_Integer/Lommen_22/twn14/generated/twn14.inline.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

; Function Attrs: noinline nounwind uwtable
define dso_local i32 @twn14(i32 noundef %0, i32 noundef %1, i32 noundef %2, i32 noundef %3, i32 noundef %4) #0 {
  %6 = alloca i32, align 4
  %7 = alloca i32, align 4
  %8 = alloca i32, align 4
  %9 = alloca i32, align 4
  %10 = alloca i32, align 4
  store i32 %0, ptr %6, align 4
  store i32 %1, ptr %7, align 4
  store i32 %2, ptr %8, align 4
  store i32 %3, ptr %9, align 4
  store i32 %4, ptr %10, align 4
  br label %11

11:                                               ; preds = %53, %5
  %12 = load i32, ptr %6, align 4
  %13 = icmp sgt i32 %12, 0
  br i1 %13, label %14, label %56

14:                                               ; preds = %11
  call void asm sideeffect "# NEXUS_SOURCE_LOOP_ID_1_PARENT_0", "~{memory},~{dirflag},~{fpsr},~{flags}"() #1, !srcloc !6
  %15 = load i32, ptr %6, align 4
  store i32 %15, ptr %7, align 4
  %16 = load i32, ptr %10, align 4
  store i32 %16, ptr %8, align 4
  %17 = load i32, ptr %9, align 4
  %18 = icmp sgt i32 %17, 0
  br i1 %18, label %19, label %53

19:                                               ; preds = %14
  br label %20

20:                                               ; preds = %41, %19
  %21 = load i32, ptr %7, align 4
  %22 = icmp ne i32 %21, 0
  br i1 %22, label %23, label %39

23:                                               ; preds = %20
  %24 = load i32, ptr %7, align 4
  %25 = load i32, ptr %7, align 4
  %26 = mul nsw i32 %24, %25
  %27 = load i32, ptr %9, align 4
  %28 = load i32, ptr %9, align 4
  %29 = mul nsw i32 %27, %28
  %30 = load i32, ptr %9, align 4
  %31 = mul nsw i32 %29, %30
  %32 = load i32, ptr %9, align 4
  %33 = mul nsw i32 %31, %32
  %34 = load i32, ptr %9, align 4
  %35 = mul nsw i32 %33, %34
  %36 = add nsw i32 %26, %35
  %37 = load i32, ptr %8, align 4
  %38 = icmp slt i32 %36, %37
  br label %39

39:                                               ; preds = %23, %20
  %40 = phi i1 [ false, %20 ], [ %38, %23 ]
  br i1 %40, label %41, label %52

41:                                               ; preds = %39
  call void asm sideeffect "# NEXUS_SOURCE_LOOP_ID_2_PARENT_1", "~{memory},~{dirflag},~{fpsr},~{flags}"() #1, !srcloc !7
  %42 = load i32, ptr %7, align 4
  %43 = mul nsw i32 -2, %42
  store i32 %43, ptr %7, align 4
  %44 = load i32, ptr %8, align 4
  %45 = mul nsw i32 3, %44
  %46 = load i32, ptr %9, align 4
  %47 = load i32, ptr %9, align 4
  %48 = mul nsw i32 %46, %47
  %49 = load i32, ptr %9, align 4
  %50 = mul nsw i32 %48, %49
  %51 = sub nsw i32 %45, %50
  store i32 %51, ptr %8, align 4
  br label %20, !llvm.loop !8

52:                                               ; preds = %39
  br label %53

53:                                               ; preds = %52, %14
  %54 = load i32, ptr %6, align 4
  %55 = sub nsw i32 %54, 1
  store i32 %55, ptr %6, align 4
  br label %11, !llvm.loop !10

56:                                               ; preds = %11
  call void asm sideeffect "# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE", "~{memory},~{dirflag},~{fpsr},~{flags}"() #1, !srcloc !11
  ret i32 0
}

attributes #0 = { noinline nounwind uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nounwind }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{i32 7, !"frame-pointer", i32 2}
!5 = !{!"clang version 18.1.4"}
!6 = !{i64 87}
!7 = !{i64 244}
!8 = distinct !{!8, !9}
!9 = !{!"llvm.loop.mustprogress"}
!10 = distinct !{!10, !9}
!11 = !{i64 397}
