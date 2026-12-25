#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int xtmp;
    int res;
    int restmp;
    x = __VERIFIER_nondet_int();
    res = 0;
    
    int old_rank1;
    int new_rank1 = x;
    while (x > 1) {
        old_rank1 = new_rank1;

        xtmp = x-2;
        restmp = 0;
        
        while (xtmp > 1) {
            xtmp = xtmp-2;
            restmp = restmp+1;
        }
        
        x = xtmp+1;
        res = res+1;
        
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1));
    }
    
    return 0;
}
