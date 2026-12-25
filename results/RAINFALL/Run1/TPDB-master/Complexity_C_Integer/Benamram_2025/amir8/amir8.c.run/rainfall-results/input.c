#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */

void amir8(int L1, int L2, int X, int Y)
{
    int A, B, i;
    int R1 = 0;
    int R2 = 0;
    while ( L2-- > 0 ) {
        A = X; B = Y;
// >>> Infill Define <<<
        for (i=0; i<L1; i++) {
// >>> Infill Update Begin <<<

            int tmp=A;
            B = A;
            A = tmp;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        }
        R1 = A;
        A = Y;
        B = X;
// >>> Infill Define <<<
        for (i=0; i<L1; i++) {
            int tmp=A;
            B = A;
            A = tmp;
        }
        R2 = A;
        X =  R1 +R2;
    }
    while (X>0) X-- ;
}
