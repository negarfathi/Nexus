#include <stdlib.h>

/*
 * gcd program (terminating) based on 
 * (Dershowitz, Lindenstrauss, Sagiv and Serebrenik, 2001)
 *
 * Date: 15.12.2013
 * Author: Amir Ben-Amram, amirben@cs.mta.ac.il
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int r, x, y;

    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    if (x<0) {x = -x;}
    if (y<0) {y = -y;}
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y;
    int new_rank2 = x;
    // >>> Infill Define <<<
    while (y>0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin <<<
        /*  the next statements compute  r = mod(x,y)   */
        r = x;
        while (r>=y) {
            r = r-y;
        }
        /* end of inlined mod */
        x = y;
        y = r;
        // >>> Infill Update End <<<
        new_rank1 = y;
        new_rank2 = x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}
