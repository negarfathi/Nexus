#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y > x) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x - y;
            new_rank1 = x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert((new_rank1 >= 0) || !(x >= 0));
        }
    }
    return 0;
}


