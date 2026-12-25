#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x = m;
    int y = m;
    int old_rank1, old_rank2;
    int new_rank1 = x + y;
    int new_rank2 = 0;
    while (x >= 2) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        x--; y = y + x;
        while (y >= x + 1 && nondet() > 0) {
            y--;
            while (y >= x + 3 && nondet() > 0) {
                x++; y = y - 2;
            }
            y--;
        }
        x--; y = y - x;
        new_rank1 = x + y;
        new_rank2 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 2));
    }
}