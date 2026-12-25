extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res,int min){
res = 0;
if (x < y) { min = x; }
    else { min = y; }
while (min == y) { __asm__ __volatile__("# NEXUS_SOURCE_LOOP_ID_1_PARENT_0" ::: "memory"); 
        y = y+1;
        res = res+1;
        if (x < y) { min = x; }
        else { min = y; }
    }
{ __asm__ __volatile__("# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE" ::: "memory"); return 0; }
}

