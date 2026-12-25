#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from Mysore_true-termination.c
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int c;
    x = __VERIFIER_nondet_int();
    c = __VERIFIER_nondet_int();
    if (c < 0) {
        int old_rank1;
        int new_rank1 = x + c;
        while (x + c >= 0) {
            old_rank1 = new_rank1;
            x = x - c;
            c = c - 1;
            new_rank1 = x + c;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x + c >= 0));
        }
    }
    return 0;
}


