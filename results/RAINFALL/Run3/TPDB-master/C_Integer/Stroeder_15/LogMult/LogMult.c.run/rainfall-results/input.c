#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int res;
    x = __VERIFIER_nondet_int();
    y = 2;
    res = 1;
    
    if (x < 0 || y < 1) { }
    else {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x - y;
        // >>> Infill Update Begin <<<
        while (x > y) {
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            y = y*y;
            res = 2*res;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x > y));
        }
    }
    
    return 0;
}
