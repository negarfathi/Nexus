#include <stdlib.h>

/*
 * Program from Fig.2 of
 * 2004LICS - Podelski, Rybalchenko - Transition Invariants
 * Program from Fig.3 of
 * 2011TACAS - Podelski,Rybalchenko - Transition Invariants and Transition 
 *                                    Predicate Abstraction for Program 
 *                                    Termination
 *
 * Date: 2014
 * Author: Caterina Urban, Matthias Heizmann
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, oldx, oldy;
	x = __VERIFIER_nondet_int();
	y = __VERIFIER_nondet_int();
// >>> Infill Define <<<
	while (x > 0 && y > 0) {
// >>> Infill Update Begin <<<

		oldx = x;
		oldy = y;
		if (__VERIFIER_nondet_int() != 0) {
			x = oldx - 1;
			y = oldx;
		} else {
			x = oldy - 2;
			y = oldx + 1;
		}
// >>> Infill Update End <<<
// >>> Infill Assert <<<
	}
	return 0;
}
