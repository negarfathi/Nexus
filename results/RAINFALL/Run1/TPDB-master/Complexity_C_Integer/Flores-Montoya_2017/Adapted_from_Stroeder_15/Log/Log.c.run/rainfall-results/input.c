#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int xtmp,int res,int restmp){
    res = 0;
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = x;
    while (x > 1) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        xtmp = x;
        restmp = 0;
        
        while (xtmp > 1) {
            xtmp = xtmp-2;
            restmp = restmp+1;
        }
        
        x = xtmp;
        res = res+1;
        
        new_rank1 = x;
        new_rank2 = xtmp;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 1));
    }
    return 0;
}