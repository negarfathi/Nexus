#include <stdlib.h>

int nondet();

void speed_popl10_simple_single(int n)
{
    int x = 0;

    int old_rank1;
    int new_rank1 = n - x;
    while (x < n) {
        old_rank1 = new_rank1;

        if (nondet() > 0)
            x = x + 1;
        else
            x = x + 1;
        new_rank1 = n - x;

        /* Non‑negativity of the ranking variables */
        //@ assert(old_rank1 >= 0);
        /* Strict decrease of the ranking tuple */
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        /* Ranking remains non‑negative while the loop guard holds */
        //@ assert(new_rank1 >= 0 || !(x < n));
    }
}

