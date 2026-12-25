#include <stdlib.h>

/*
 * Program from Fig.4 of
 * 2011TACAS - Podelski,Rybalchenko - Transition Invariants and Transition Predicate Abstraction for Program Termination
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
	int x, y;
	x = __VERIFIER_nondet_int();
	y = __VERIFIER_nondet_int();
	int old_rank1, old_rank2;
	int new_rank1 = x;
	int new_rank2 = y;
	while (x > 0 && y > 0) {
		old_rank1 = new_rank1;
		old_rank2 = new_rank2;

		if (__VERIFIER_nondet_int() != 0) {
			x = x - 1;
			y = __VERIFIER_nondet_int();
		} else {
			y = y - 1;
		}
		new_rank1 = x;
		new_rank2 = y;
		//@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
		//@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 && y > 0));
	}
	return 0;
}


