#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */
 extern int nondet();

void amir9(int x1, int x2, int x3)
{
    int x4 = 0;
    while (x3-- > 0) {
        x2 = x2+x4;
        x4 = x3;
        if (nondet()) {
            x1 = x1+x3;
        } else {
         x2 = x2+x3;
        }
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x2;
    while (x2 > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x2--;
        new_rank1 = x2;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x2 > 0));
    }
}