#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x=m;
    int y=m;
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x;
    while(x>=2) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

        x--; y = y+x;
        while(y>=x && nondet()>0) y--;
        x--; y = y-x;

        // >>> Infill Update End <<<
        new_rank1 = x;

        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x>=2));
    }
}