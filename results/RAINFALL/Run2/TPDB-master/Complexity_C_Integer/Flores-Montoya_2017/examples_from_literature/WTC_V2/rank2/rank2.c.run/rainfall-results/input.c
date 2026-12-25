#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x=m;
    int y=m;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = y;
    while(x>=2) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x--; y = y+x;
        while(y>=x && nondet()>0) y--;
        x--; y = y-x;
        new_rank1 = x;
        new_rank2 = y;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 2));
    }
}