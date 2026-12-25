#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x=m;
    int y=m;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x + y;
    while(x>=2) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

        x--; y = y+x;
        while(y>=x+1 && nondet()>0) {
            y--;
            while(y>=x+3 && nondet()>0) {
                x++; y = y-2;
            }
            y--;
        }
        x--; y = y-x;
        // >>> Infill Update End <<<
        new_rank1 = x + y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x>=2));
    }
}