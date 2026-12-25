#include <stdlib.h>

//taken from cBench office_ispell/src/dump.c subsetdump 883

int random();

//Complexity: O(n)
void subsetdump(int limit) 
{
    int cnum;
    int rangestart;
    int old_rank1, new_rank1 = limit;
    for (cnum = 0; cnum < limit; cnum++) {
        old_rank1 = new_rank1;
        if (random()) {
            for (rangestart = cnum; cnum < limit; cnum++) {
                if (random())
                    break;
            }
            if (random()) {
                while (rangestart < cnum)
                    rangestart++;
            }
        }
        new_rank1 = limit - cnum;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(cnum < limit));
    }
}