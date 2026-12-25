#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */
 extern int nondet();

void amir3(int x5, int x1, int x2)
{
    int x3 = 0;
    int x4 = 0;
    while (x5-- > 0) {
        if (nondet()) {
            x3 = x1+x2;
            x4 = x2;
        }  else {
            x3 = x2;
            x4 = x1+x2;
        }
        x1 = x3+x4;
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x1;
    while (x1 > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        x1--;
        // >>> Infill Update End <<<
        new_rank1 = x1;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x1 > 0));
    }
}