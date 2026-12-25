#include <stdlib.h>

int random();

void subsetdump(int limit) 
{
    int cnum;
    int rangestart;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = limit;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    for (cnum = 0; cnum < limit; cnum++) {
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