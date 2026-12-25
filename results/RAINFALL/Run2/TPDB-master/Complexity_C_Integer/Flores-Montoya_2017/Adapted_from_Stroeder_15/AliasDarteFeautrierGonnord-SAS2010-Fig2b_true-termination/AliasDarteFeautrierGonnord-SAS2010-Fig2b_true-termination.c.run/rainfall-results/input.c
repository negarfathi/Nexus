#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
while (x >= 2) {
		x = x - 1;
        y = y + x;
// >>> Infill Define <<<
		while (y >= x + 1 && __VERIFIER_nondet_int() != 0) {
// >>> Infill Update Begin <<<

			y = y - 1;
			while (y >= x + 3 && __VERIFIER_nondet_int() != 0) {
				x = x + 1;
                y = y - 2;
			}
			y = y - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
		}
		x = x - 1;
        y = y - x;
	}
return 0;
}

