#include <stdlib.h>

/*
 * Program from Fig.1 of
 * 2005ICALP - Bradley,Manna,Sipma - The Polyranking Principle
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, N;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    N = __VERIFIER_nondet_int();
    // continue only for values where there won't be any overflow or underflow
    // on systems where sizeof(int)=4 holds.
    if (N < 536870912 && x < 536870912 && y < 536870912 && x >= -1073741824) {
        if (x + y >= 0) {
            // >>> Infill Define <<<
            int old_rank1;
            int new_rank1 = N - x;
            while (x <= N) {
                // >>> Infill Update Begin <<<
                old_rank1 = new_rank1;
                // >>> Infill Update End <<<
                if (__VERIFIER_nondet_int() != 0) {
                    x = 2*x + y;
                    y = y + 1;
                } else {
                    x = x + 1;
                }
                new_rank1 = N - x;
                // >>> Infill Assert <<<
                //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
                //@ assert(new_rank1 >= 0 || !(x <= N));
            }
        }
    }
    return 0;
}


