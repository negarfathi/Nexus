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
    if (x + y <= 0) { 
// >>> Infill Define <<<
        int old_rank1, new_rank1;
// >>> Infill Update Begin <<<

        old_rank1 = new_rank1;

// >>> Infill Update End <<<
// >>> Infill Assert <<<
        //@ assert(old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
        x = x + x + y;
        y = y - 1;
    }
    }
    return 0;
}
