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
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Define <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update Begin <<<
            x = x - y;
            // >>> Infill Update End <<<
            new_rank1 = x;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
            // >>> Infill Assert <<<
        }
    }
    return 0;
}


