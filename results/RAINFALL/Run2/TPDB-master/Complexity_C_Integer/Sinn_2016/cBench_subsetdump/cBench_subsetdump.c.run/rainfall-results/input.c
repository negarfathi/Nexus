#include <stdlib.h>

//taken from cBench office_ispell/src/dump.c subsetdump 883

int random();

//Complexity: O(n)
void subsetdump(int limit) 
{
    int cnum;
    int rangestart;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = limit;
    // >>> Infill Update Begin <<<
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
        // >>> Infill Update End <<<
        new_rank1 = limit - cnum;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(cnum < limit));
    }
}