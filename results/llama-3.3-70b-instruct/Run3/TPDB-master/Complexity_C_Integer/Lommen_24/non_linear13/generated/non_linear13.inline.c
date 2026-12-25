int non_linear13(int x1, int x2, int x3) {
  while(x1 > 0) { __asm__ __volatile__("# NEXUS_SOURCE_LOOP_ID_1_PARENT_0" ::: "memory"); 
    x1 = x1 - 1;
    x2 = 2*x2;
  }
  while(x3 < x2 && x3 > 0) { __asm__ __volatile__("# NEXUS_SOURCE_LOOP_ID_2_PARENT_0" ::: "memory"); 
    x2 = 2*x2;
    x3 = 3*x3;
  }
  { __asm__ __volatile__("# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE" ::: "memory"); return 0; }
}
