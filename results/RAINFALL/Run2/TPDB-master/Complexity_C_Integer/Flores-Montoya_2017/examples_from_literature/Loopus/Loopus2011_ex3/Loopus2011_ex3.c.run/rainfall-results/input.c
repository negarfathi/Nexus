#include <stdlib.h>

void Loopus2011_ex3(int x, int b){
    int old_rank1, new_rank1;
    new_rank1 = b ? 255 - x : x;
    while (0 < x && x < 255){
        old_rank1 = new_rank1;
        if (b) x = x + 1;
        else x = x - 1; 
        new_rank1 = b ? 255 - x : x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(0 < x && x < 255));
    }
}