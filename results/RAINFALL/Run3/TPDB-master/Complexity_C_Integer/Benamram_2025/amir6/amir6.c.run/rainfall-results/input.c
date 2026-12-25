#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */
 extern int nondet();

void amir6(int x4, int x1, int x2, int x3)
{
// >>> Infill Define <<<
    while (x4-- > 0) {
// >>> Infill Update Begin <<<

        if (nondet()) {
            x2 = x1+x2+x3;
        } else {
         x1 = x2;
         x2 = x3;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    while (x2 > 0) {
        x2--;
    }
}
