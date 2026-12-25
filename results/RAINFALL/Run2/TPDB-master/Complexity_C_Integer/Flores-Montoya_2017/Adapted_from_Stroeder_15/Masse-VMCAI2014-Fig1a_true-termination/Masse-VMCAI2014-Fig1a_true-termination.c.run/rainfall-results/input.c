#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
// >>> Infill Define <<<
while (a >= 0) {
// >>> Infill Update Begin <<<

		a = a + b;
		if (b >= 0) {
			b = -b - 1;
		} else {
			b = -b;
		}
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
return 0;
}

