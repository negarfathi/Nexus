#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int N){
if (N < 536870912 && x < 536870912 && y < 536870912 && x >= -1073741824) {
    	if (x + y >= 0) {
            int old_rank1;
            int new_rank1 = N - x;
	    	while (x <= N) {
                old_rank1 = new_rank1;
		    	if (__VERIFIER_nondet_int() != 0) {
			    	x = 2*x + y;
				    y = y + 1;
    			} else {
	    			x = x + 1;
		    	}
                new_rank1 = N - x;
                //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
                //@ assert(new_rank1 >= 0 || !(x <= N));
		    }
	    }
	}
return 0;
}


