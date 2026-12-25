#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */
 extern int nondet();

void amir1(int x4, int x1, int x2)
{
    int x3 = 0;
    while (x4-- > 0) {
        x3 = x1+x2;
        if (nondet())
            x1 = x3;
        else
            x1 = x2;
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x3;
    while (x3 > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x3--;
        new_rank1 = x3;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x3 > 0));
    }
}