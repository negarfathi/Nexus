#include <stdlib.h>

int nondet();

void random1d(int max) {
    int a, x;
    if (max > 0) {
        a = 0;
        x = 1;
        int old_rank1, old_rank2;
        int new_rank1 = max - x + 1;
        int new_rank2 = a + max;
        while (x <= max) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            if (nondet() > 0)
                a = a + 1;
            else
                a = a - 1;
            x = x + 1;
            new_rank1 = max - x + 1;
            new_rank2 = a + max;
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x <= max));
        }
    }
}


