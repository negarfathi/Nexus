#include <stdlib.h>

int nondet();

void speed_popl10_sequential_single(int n)
{
    int x = 0;

    int old_rank1, old_rank2;
    int new_rank1 = n - x;
    int new_rank2 = 0; /* constant component */

    while (x < n) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (nondet() > 0) break;
        x = x + 1;

        new_rank1 = n - x;
        /* new_rank2 remains 0 */

        /* Non‑negativity of ranking components */
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0);

        /* Lexicographic decrease */
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));

        /* Termination condition */
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
    }

    while (x < n)
        x = x + 1;
}