#include <stdlib.h>

int nondet();

void Loopus2011_ex1(int n){
    int i = 0; int j;

    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - i;
    while(i < n){
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

        i++; j = 0;
        while((i < n) && nondet()>0){
            i++; j++;
        }
        if (j > 0)
            i--;

        // >>> Infill Update End <<<
        new_rank1 = n - i;

        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < n));
    }
}