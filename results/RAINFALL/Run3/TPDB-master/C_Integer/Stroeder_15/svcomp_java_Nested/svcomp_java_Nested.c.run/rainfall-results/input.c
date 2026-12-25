#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j;
    int c;
    c = 0;
    i = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 10 - i;
    int new_rank2;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0);
    //@ assert((new_rank1 >= 0) || !(i < 10));
    while (i < 10) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0);
        //@ assert((new_rank1 >= 0) || !(i < 10));
        j = 3;
        new_rank2 = 12 - j;
        while (j < 12) {
            j = j - 1;
            c = c + 1;
            j = j + 2;
            new_rank2 = 12 - j;
            //@ assert((old_rank2 > new_rank2) && old_rank2 >= 0);
            //@ assert((new_rank2 >= 0) || !(j < 12));
        }
        i = i + 1;
        new_rank1 = 10 - i;
        new_rank2 = 12 - j;
    }
    return 0;
}
