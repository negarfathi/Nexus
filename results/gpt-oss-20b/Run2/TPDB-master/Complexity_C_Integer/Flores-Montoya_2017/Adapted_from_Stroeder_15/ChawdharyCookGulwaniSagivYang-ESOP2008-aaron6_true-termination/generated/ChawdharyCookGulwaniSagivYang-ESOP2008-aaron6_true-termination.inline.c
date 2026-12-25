extern int __VERIFIER_nondet_int(void);

int foo(int x,int tx,int y,int ty,int n){
if (x + y >= 0) {
		while (x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1) { __asm__ __volatile__("# NEXUS_SOURCE_LOOP_ID_1_PARENT_0" ::: "memory"); 
			if (__VERIFIER_nondet_int() != 0) {
				tx = x;
				ty = y;
				x = __VERIFIER_nondet_int();
				y = __VERIFIER_nondet_int();
			} else {
				tx = x;
				x = __VERIFIER_nondet_int();
			}
		}
	}
{ __asm__ __volatile__("# NEXUS_SOURCE_RETURN_DEPTH_0_IDS_NONE" ::: "memory"); return 0; }
}

