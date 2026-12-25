#include <stdlib.h>

int twn10(int a, int b, int c, int d) {
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = c + b;
    int new_rank2 = b;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while(c + d > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        a = 2;
        b = b + 1;
        c = -2*c - a;
        d = b;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(c + d > 0));
    }
    return 0;
}
