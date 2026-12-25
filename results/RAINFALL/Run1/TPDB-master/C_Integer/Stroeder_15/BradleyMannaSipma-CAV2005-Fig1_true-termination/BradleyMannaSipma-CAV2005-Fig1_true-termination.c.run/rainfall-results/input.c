#include <stdlib.h>

/*
 * Program from Fig.1 of
 * 2005CAV - Bradley,Manna,Sipma - Linear Ranking with Reachability
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int y1, y2;
    y1 = __VERIFIER_nondet_int();
    y2 = __VERIFIER_nondet_int();
    if (y1 > 0 && y2 > 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = y1 + y2;
        while (y1 != y2) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            if (y1 > y2) {
                y1 = y1 - y2;
            } else {
                y2 = y2 - y1;
            }
            new_rank1 = y1 + y2;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(y1 != y2));
        }
    }
    return 0;
}


