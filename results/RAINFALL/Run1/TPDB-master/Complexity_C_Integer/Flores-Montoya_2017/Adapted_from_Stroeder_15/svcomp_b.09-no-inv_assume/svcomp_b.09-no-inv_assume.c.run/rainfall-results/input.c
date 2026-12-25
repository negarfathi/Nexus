#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
c = 0;
if (x > 0 && y > 0) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    while (!(x == 0)) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (x > y) {
            x = y;
        } else {
            x = x - 1;
        }
        c = c + 1;
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && (new_rank1 >= 0 || x == 0));
    }
}
return 0;
}