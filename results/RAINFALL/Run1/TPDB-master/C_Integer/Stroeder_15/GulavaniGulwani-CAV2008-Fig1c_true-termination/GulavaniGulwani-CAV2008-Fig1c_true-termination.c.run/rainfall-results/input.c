#include <stdlib.h>

/*
 * Program from Fig.1c of
 * 2008CAV - Gulavani,Gulwani - A Numerical Abstract Domain Based on Expression Abstraction and Max Operator with Application in Timing Analysis
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, i, n;
    x = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    i = i + 1;
    x = x + 1;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
    // >>> Infill Update End <<<
    new_rank1 = n - x;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
    return 0;
}
