#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from Gothenburg_true-termination.c
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y, a, b;
    a = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (a == b + 1 && x < 0) {
        // >>> Infill Define <<<
        int old_rank1, new_rank1 = y;
        while (x >= 0 || y >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x + a - b - 1;
            y = y + b - a - 1;
            new_rank1 = y;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0 || y >= 0));
        }
    }
    return 0;
}
