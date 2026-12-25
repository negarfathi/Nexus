#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int an,int bn){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (an >= i ? an - i : 0);
    int new_rank2 = (bn >= j ? bn - j : 0);
    while ((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (an >= i && bn >= j) {
            if (__VERIFIER_nondet_int() != 0) {
                j = j + 1;
            } else {
                i = i + 1;
            }
        } else {if (an >= i && bn <= j) {
            i = i + 1;
        } else {if (an <= i && bn >= j) {
            j = j + 1;
        }}}
        new_rank1 = (an >= i ? an - i : 0);
        new_rank2 = (bn >= j ? bn - j : 0);
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)));
    }
return 0;
}

