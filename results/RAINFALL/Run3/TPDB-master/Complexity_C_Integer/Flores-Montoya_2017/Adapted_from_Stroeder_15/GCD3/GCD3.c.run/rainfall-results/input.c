#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int tmp,int xtmp){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (x > y) ? x : y;
    int new_rank2 = (x > y) ? y : x;
    while(y > 0 && x > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        tmp = y;
        xtmp = x;
        
        if(y == 0) {
            y = y;
        }
        else {
            if(y < 0) {
                xtmp = -xtmp;
            }
        }
        if(xtmp > 0) {
            while(xtmp>=y) {
                xtmp = xtmp - y;
            }
            y = xtmp;
        } else {
            while(xtmp < 0) {
                xtmp = xtmp - y;
            }
            y = xtmp;
        }
        
        x = tmp;
        // Update ranking after modifications
        new_rank1 = (x > y) ? x : y;
        new_rank2 = (x > y) ? y : x;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y > 0 && x > 0));
    }
    return 0;
}