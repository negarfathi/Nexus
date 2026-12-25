#include <stdlib.h>

/*
 * Program from Figure 8 of
 * 2013ATVA - Heizmann, Hoenicke, Leike, Podelski - Linear Ranking for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (2*y >= 1) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x - 2*y + 1;
            new_rank1 = x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}


