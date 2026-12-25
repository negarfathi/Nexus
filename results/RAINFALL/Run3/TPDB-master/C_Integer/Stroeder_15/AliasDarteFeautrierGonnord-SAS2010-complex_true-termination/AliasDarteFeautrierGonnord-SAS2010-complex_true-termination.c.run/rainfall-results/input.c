#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int a, b;
	a = __VERIFIER_nondet_int();
	b = __VERIFIER_nondet_int();
// >>> Infill Define <<<
	while (a < 30) {
// >>> Infill Update Begin <<<

		while (b < a) {
			if (b > 5) {
				b = b + 7;
			} else {
				b = b + 2;
            }
			if (b >= 10 && b <= 12) {
				a = a + 10;
			} else {
				a = a + 1;
            }
		}
		a = a + 2;
		b = b - 10;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	return 0;
}
