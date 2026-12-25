#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    
    while (x >= 0) {
        x = x+1;
        y = 1;
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x - y;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        y = y+1;
        new_rank1 = x - y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y));
    }
    x = x-2;
    
    return 0;
}
