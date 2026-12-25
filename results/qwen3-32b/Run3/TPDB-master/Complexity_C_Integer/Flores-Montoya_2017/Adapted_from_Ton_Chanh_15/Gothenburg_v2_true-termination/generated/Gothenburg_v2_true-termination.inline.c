extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int a,int b){
if (a == b + 1 && x < 0) {
	    while (x >= 0 || y >= 0) { __asm__ __volatile__("# NEXUS_SOURCE_LOOP_ID_1_PARENT_0" ::: "memory"); 
		    x = x + a - b - 1;
	    	y = y + b - a - 1;
    	}
	}
{ __asm__ __volatile__("# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE" ::: "memory"); return 0; }
}

