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
        while(tmp!=id && __VERIFIER_nondet_int() != 0) {
// >>> Infill Update Begin <<<

            if (tmp <= maxId) {
                tmp = tmp + 1;
            } else {
                tmp = 0;
            }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
    }


    return 0;
}
