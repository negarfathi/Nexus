#include <stdlib.h>

int nondet();

int random2d(int N) {
    int x;
    int y;
    int i;
    int r;

    x = 0;
    y = 0;
    i = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int old_rank2;
    int new_rank1 = N - i;
    int new_rank2 = 0;
    // >>> Infill Define End <<<
    while (i < N) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        i = i + 1;
        r = nondet();
        if (r >= 0 && r <= 3) {
            if (r == 0) x = x + 1;
            else if (r == 1) x = x - 1;
            else if (r == 2) y = y + 1;
            else if (r == 3) y = y - 1;
        }
        new_rank1 = N - i;
        new_rank2 = 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < N));
        // >>> Infill Assert End <<<
    }
    return 0;
}


