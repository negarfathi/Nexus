#include <stdlib.h>

int nondet();

void rank2(int m)
{
    int x=m;
    int y=m;
    int old_rank1, new_rank1;
    new_rank1 = x + y;
    while(x>=2) {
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
        new_rank1 = x + y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x>=2));
    }
}