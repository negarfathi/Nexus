#include <stdlib.h>

/*
 * Program used in the experimental evaluation of the following paper.
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j, m, n;
    n = __VERIFIER_nondet_int();
    m = __VERIFIER_nondet_int();
    if (m > 0 && n > m) {
        i = 0;
        j = 0;
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = n - i;
        int new_rank2 = m - j;
        // >>> Infill Update Begin <<<
        // (No code here; will be inserted inside the loop)
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // (No code here; will be inserted inside the loop)
        while (i < n) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            // >>> Infill Update End <<<
            if (j < m) {
                j = j + 1;
            } else {
                j = 0;
                i = i + 1;
            }
            // >>> Infill Update End <<<
            new_rank1 = n - i;
            new_rank2 = m - j;
            // >>> Infill Assert <<<
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < n));
        }
    }
    return 0;
}


