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
        int old_rank1, old_rank2;
        int new_rank1 = (y1 > y2 ? y1 : y2);
        int new_rank2 = (y1 > y2 ? y2 : y1);
        while (y1 != y2) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            if (y1 > y2) {
                y1 = y1 - y2;
            } else {
                y2 = y2 - y1;
            }
            new_rank1 = (y1 > y2 ? y1 : y2);
            new_rank2 = (y1 > y2 ? y2 : y1);
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y1 != y2));
        }
    }
    return 0;
}


