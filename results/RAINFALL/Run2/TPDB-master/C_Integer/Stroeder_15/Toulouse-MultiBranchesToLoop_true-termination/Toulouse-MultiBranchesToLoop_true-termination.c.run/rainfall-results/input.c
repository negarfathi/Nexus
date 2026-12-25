#include <stdlib.h>

//#Termination
/*
 * Date: November 2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * 
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int z;
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    if (__VERIFIER_nondet_int() != 0) {
        x = 1;
    } else {
        x = -1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
    if (x > 0) {
        x = x + 1;
    } else {
        x = x - 1;
    }
// >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = (x > 0) ? (100 - y) : (100 - z);
    new_rank2 = 0;
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
// >>> Infill Update End <<<
    y = y+x;
    z = z-x;
    new_rank1 = (x > 0) ? (100 - y) : (100 - z);
    new_rank2 = 0;
// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y<100 && z<100));
    }
    return 0;
}
