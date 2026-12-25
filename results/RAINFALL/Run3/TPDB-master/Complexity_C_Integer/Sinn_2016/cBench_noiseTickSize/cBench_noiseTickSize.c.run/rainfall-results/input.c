#include <stdlib.h>

int nondet();

void noiseTickSize(int DELTAS)
{
    int i;
    int j;

    /*unsigned deltas[DELTAS];
    unsigned t;
    struct timeval tv_base, tv_old, tv_new;*/

    i = j = 0;
    //gettimeofday(&tv_base, 0);
    //tv_old = tv_base;
// >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = DELTAS - i;
    int new_rank2 = 10000 - j;
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
// >>> Infill Update End <<<
    new_rank1 = DELTAS - i;
    new_rank2 = 10000 - j;

// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < DELTAS));

    do {
        //gettimeofday(&tv_new, 0);
        if (nondet()) { //tv_new.tv_usec > tv_old.tv_usec + 2
            i++;
            //tv_base = tv_new;
            j = 0;
        }

        //tv_old = tv_new;

        /*
         * If we are forever getting <= 2 us, then just assume
        // >>> Infill Update Begin <<<
    
            * it's 2 us.
         */
        if (j++ > 10000)
            return;// 2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    } while (i < DELTAS);

    //t = deltas[DELTAS / 2];	/* Median */

    //return t;
}