#include <stdlib.h>

/* An example that looks simple, given to me by Genady Trifon
 * Date: 15.12.2013
 * Author: Amir Ben-Amram, amirben@cs.mta.ac.il
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j;
    j = 1;
    i = 10000;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i - j;
    while (i-j >= 1) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        j = j + 1;
        i = i - 1;
        new_rank1 = i - j;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i - j >= 1));
    }  
    return 0;
}


