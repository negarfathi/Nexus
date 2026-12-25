#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int an,int bn,int tk){
    int old_rank1, old_rank2;
    int new_rank1 = (i <= an) ? (an - i) : 0;
    int new_rank2 = (j <= bn) ? (bn - j) : 0;
    while (((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)) && k >= tk + 1) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (an >= i && bn >= j) {
            if (__VERIFIER_nondet_int() != 0) {
                j = j + k;
                tk = k;
                k = __VERIFIER_nondet_int();
            } else {
                i = i + 1;
            }
        } else {if (an >= i && bn <= j) {
            i = i + 1;
        } else {if (an <= i && bn >= j) {
            j = j + k;
            tk = k;
            k = __VERIFIER_nondet_int();
        }}}
        new_rank1 = (i <= an) ? (an - i) : 0;
        new_rank2 = (j <= bn) ? (bn - j) : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(((an >= i && bn >= j) || (an >= i && bn <= j) || (an <= i && bn >= j)) && k >= tk + 1));
    }
    return 0;
}


