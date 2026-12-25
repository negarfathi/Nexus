#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int tmp;
    int xtmp;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x + y + (x < y ? 1 : 0);
    while(y > 0 && x > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
    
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
        // >>> Infill Update End <<<
        new_rank1 = x + y + (x < y ? 1 : 0);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0 && x > 0));
    }
    
    return 0;
}
