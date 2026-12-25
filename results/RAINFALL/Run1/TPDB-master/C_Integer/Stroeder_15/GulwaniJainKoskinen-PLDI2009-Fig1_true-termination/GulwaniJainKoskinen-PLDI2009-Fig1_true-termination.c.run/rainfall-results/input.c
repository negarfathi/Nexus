#include <stdlib.h>

//#Termination
/*
 * Program from Fig.1a of
 * 2009PLDI - Gulwani,Jain,Koskinen - Control-flow refinement and progress invariants for bound analysis
 *
 * Date: 9.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int id, maxId, tmp;
    id = __VERIFIER_nondet_int();
    maxId = __VERIFIER_nondet_int();


    if(0 <= id && id < maxId) {
        tmp = id+1;
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1, new_rank2;
        int nondet;
        new_rank1 = (id - tmp + maxId + 1) % (maxId + 1);
        new_rank2 = (tmp <= maxId) ? 0 : 1;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        nondet = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        while(tmp!=id && __VERIFIER_nondet_int() != 0) {
            if (tmp <= maxId) {
                tmp = tmp + 1;
            } else {
                tmp = 0;
            }
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            nondet = __VERIFIER_nondet_int();
            // >>> Infill Update End <<<
            new_rank1 = (id - tmp + maxId + 1) % (maxId + 1);
            new_rank2 = (tmp <= maxId) ? 0 : 1;
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(tmp != id && nondet != 0));
        }
    }


    return 0;
}
