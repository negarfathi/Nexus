#include <stdlib.h>

/*
 * Program from Ex.1 of
 * 2004VMCAI - Podelski,Rybalchenko - A complete method for the synthesis of linear ranking functions
 *
 * Date: 2014
 * Author: Caterina Urban, Matthias Heizmann
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j, nondetNat, nondetPos;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = i - j;
    while (i - j >= 1) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        nondetNat = __VERIFIER_nondet_int();
        if (nondetNat < 0) {
            nondetNat = -nondetNat;
        }
        i = i - nondetNat;
        nondetPos = __VERIFIER_nondet_int();
        if (nondetPos < 0) {
            nondetPos = -nondetPos;
        }
        nondetPos = nondetPos + 1;
        j = j + nondetPos;
        // >>> Infill Update End <<<
        new_rank1 = i - j;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i - j >= 1));
    }
    return 0;
}
