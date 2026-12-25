#include <stdlib.h>

//taken from SPEC CPU2006	hmmer/src/masks.c 	XNU

int nondet();

//O(n)
void xnu(int len) {
    int beg = 0;
    int end = 0;
    int i = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = len - i;
    while (i < len) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        i++;
        if (nondet())
            end = i;
        if (nondet()) {
            int k = beg;
            while (k < end)
                k++;
            end = i;
            beg = end;
        } else if (nondet()) {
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