#include <stdlib.h>

int nondet();

void Loopus2015_big(int len) {
    int beg=0,end=0,i = 0;
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = len - i;
    while(i < len) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

        i++;
        if (nondet())
            end = i;
        if (nondet()) {
            int k = beg;
            while (k < end){
                k++;
            }
            end = i;
            beg = end;
        } else if(nondet()) {
            end = i;
            beg = end;
        }
        // >>> Infill Update End <<<
        new_rank1 = len - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < len));
    }
}