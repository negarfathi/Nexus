#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from the example Bangalore_true-termination.c
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y < 1) {
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0) {
            old_rank1 = new_rank1;
            x = x - y;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}


