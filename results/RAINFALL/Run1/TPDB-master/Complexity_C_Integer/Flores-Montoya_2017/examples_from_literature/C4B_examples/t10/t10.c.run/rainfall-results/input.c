#include <stdlib.h>

int nondet();

void t10(int x, int y)
{
    int old_rank1, old_rank2;
    int new_rank1 = x - y;
    int new_rank2 = 0;

    while (x > y) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (nondet() > 0)
            y = y + 1;
        else
            x = x - 1;

        new_rank1 = x - y;
        new_rank2 = 0;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > y));
    }
}

