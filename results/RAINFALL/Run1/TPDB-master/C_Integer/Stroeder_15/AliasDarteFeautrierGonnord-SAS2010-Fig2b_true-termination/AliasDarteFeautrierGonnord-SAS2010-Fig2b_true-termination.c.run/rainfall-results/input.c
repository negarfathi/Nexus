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
    int x, y;
	x = __VERIFIER_nondet_int();
	y = __VERIFIER_nondet_int();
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
