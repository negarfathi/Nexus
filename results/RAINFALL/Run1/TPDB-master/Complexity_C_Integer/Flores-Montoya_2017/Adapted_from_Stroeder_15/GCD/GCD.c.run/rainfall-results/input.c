#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int tmp,int xtmp){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = y > 0 ? y : -y;
    // >>> Infill Update Begin <<<
    while(y != 0) {
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        tmp = y;
        xtmp = x;
        
        if(x <= 0 || y <= 0) {
            y = 0;
        } else {
            if (x == y) {
                y = 0;
            } else {
                while(xtmp>y) {
                    xtmp = xtmp - y;
                }
            }
        }
        
        y = xtmp;
        x = tmp;
        new_rank1 = y > 0 ? y : -y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y != 0));
    }
    return 0;
}
