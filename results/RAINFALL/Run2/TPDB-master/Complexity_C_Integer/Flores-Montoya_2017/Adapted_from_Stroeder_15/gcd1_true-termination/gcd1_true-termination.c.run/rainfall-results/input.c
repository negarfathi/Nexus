#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int r,int x,int y){
    if (x<0) {x = -x;}
    if (y<0) {y = -y;}
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = y;
    while (y>0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        
        r = x;
        while (r>=y) {
            r = r-y;
        }
        
        x = y;
        y = r;
        // >>> Infill Update End <<<
        new_rank1 = y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
    return 0;
}
