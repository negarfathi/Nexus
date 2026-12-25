#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int nondetNat,int nondetPos){
    int old_rank1;
    int new_rank1 = i - j;
    while (i - j >= 1) {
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

        new_rank1 = i - j;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i - j >= 1));
    }
    return 0;
}


