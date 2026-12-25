#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int tx){
// >>> Infill Define <<<
while (x >= y && x <= tx + z) {
// >>> Infill Update Begin <<<

		if (__VERIFIER_nondet_int() != 0) {
			z = z - 1;
			tx = x;
			x = __VERIFIER_nondet_int();
		} else {
			y = y + 1;
		}
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
return 0;
}

