#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int range,int up){
    range = 20;
    up = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (up==0) ? i : (range - i);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(0 <= i && i <= range));
    while (0 <= i && i <= range) {
        // >>> Infill Update Begin <<<
        if (i == 0) {
            up = 1;
        }
        if (i == range) {
            up = 0;
        }
        if (up == 1) {
            i = i+1;
        }
        if (up == 0) {
            i = i-1;
        }
        if (i == range-2) {
            range = range-1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        old_rank1 = new_rank1;
        new_rank1 = (up==0) ? i : (range - i);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(0 <= i && i <= range));
    }
    return 0;
}
