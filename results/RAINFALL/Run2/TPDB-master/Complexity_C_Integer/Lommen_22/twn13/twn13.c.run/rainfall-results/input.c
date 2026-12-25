#include <stdlib.h>

int twn13(int a, int b, int c) {
    if (c < 0) {
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = b;
        int new_rank2 = a + b * b;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        a = a + b * b * c;
        b = b - 2 * c * c;
        c = c;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a + b * b > 0));
    }
    return 0;
}
