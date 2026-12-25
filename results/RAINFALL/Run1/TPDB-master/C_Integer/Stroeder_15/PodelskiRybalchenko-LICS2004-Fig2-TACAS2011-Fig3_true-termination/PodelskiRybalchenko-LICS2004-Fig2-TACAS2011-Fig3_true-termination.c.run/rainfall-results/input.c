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
    int old_rank1, old_rank2;
    int new_rank1 = x + y;
    int new_rank2 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        oldx = x;
        oldy = y;
        if (__VERIFIER_nondet_int() != 0) {
            x = oldx - 1;
            y = oldx;
        } else {
            x = oldy - 2;
            y = oldx + 1;
        }
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        new_rank1 = x + y;
        new_rank2 = x;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 && y > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}
