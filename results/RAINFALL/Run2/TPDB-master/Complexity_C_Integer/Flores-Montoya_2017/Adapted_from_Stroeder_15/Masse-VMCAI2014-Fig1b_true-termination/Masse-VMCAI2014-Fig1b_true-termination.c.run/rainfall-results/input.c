#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
// >>> Infill Define <<<
while (x <= 100) {
// >>> Infill Update Begin <<<

		if (__VERIFIER_nondet_int() != 0) {
			x = -2*x + 2;
		} else {
			x = -3*x - 2;
		}
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
return 0;
}

