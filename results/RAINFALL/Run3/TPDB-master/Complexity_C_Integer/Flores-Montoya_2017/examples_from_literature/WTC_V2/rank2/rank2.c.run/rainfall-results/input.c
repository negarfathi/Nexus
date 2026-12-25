#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x=m;
    int y=m;
    int old_rank1;
    int new_rank1 = x;
    while(x>=2) {
        old_rank1 = new_rank1;
        x--; y = y+x;
        while(y>=x && nondet()>0) y--;
        x--; y = y-x;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x>=2));
    }
}