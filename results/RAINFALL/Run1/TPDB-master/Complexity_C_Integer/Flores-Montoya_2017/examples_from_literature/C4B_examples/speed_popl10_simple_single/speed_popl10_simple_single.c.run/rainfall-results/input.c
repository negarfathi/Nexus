#include <stdlib.h>

int nondet();

void speed_popl10_simple_single(int n)
{
    int x = 0;

    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = n - x;
    int new_rank2 = 0;
    // >>> Infill Define End <<<
    while (x < n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (nondet() > 0)
            x = x + 1;
        else
            x = x + 1;
        new_rank1 = n - x;
        new_rank2 = 0;

        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
        // >>> Infill Assert End <<<
    }
}


