#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
// >>> Infill Define <<<
while (x >= 0) {
// >>> Infill Update Begin <<<

		if (__VERIFIER_nondet_int() != 0) {
			x = x + y;
		} else {
			x = x + z;
		}
		y = y + z;
		z = z - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
return 0;
}

