#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from Cairo_true-termination.c
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    x = __VERIFIER_nondet_int();
    if (x > 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = (x > 0) ? x : 0;
        // >>> Infill Define <<<
        while (x != 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update Begin <<<
            x = x - 2;
            // >>> Infill Update End <<<
            new_rank1 = (x > 0) ? x : 0;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x != 0));
            // >>> Infill Assert <<<
        }
    }
    return 0;
}


