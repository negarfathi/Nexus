#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int y){
    i = 0;
    if (x!=0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Define End <<< (not needed)
        while (x > 0 && y > 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update Begin End <<< (not needed)
            i = i + 1;
            x = (x - 1)- (y - 1);
            // >>> Infill Update End <<<
            new_rank1 = x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
        }
    }
    return 0;
}


