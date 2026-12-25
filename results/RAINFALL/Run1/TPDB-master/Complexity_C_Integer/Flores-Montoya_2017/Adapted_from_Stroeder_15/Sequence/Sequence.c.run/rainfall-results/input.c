#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    i = 0;
    j = 5;
    // >>> Infill Define <<<
    int old_rank1, new_rank1, old_rank2, new_rank2;
    new_rank1 = 100 - i - 1;
    new_rank2 = 21 - j - 1;
    //@ assert(new_rank1 >= 0 && new_rank2 >= 0);
    //@ assert(!(i < 100 || j < 21) || (new_rank1 > 0 && new_rank2 > 0));
    //@ assert(!(i < 100) || new_rank1 > 0);
    //@ assert(!(j < 21) || new_rank2 > 0);
    // >>> Infill Update End <<<
    new_rank1 = 100 - i - 1;
    new_rank2 = 21 - j - 1;
    // >>> Infill Assert <<<
    //@ assert(new_rank1 >= 0 && new_rank2 >= 0);
    //@ assert(!(i < 100 || j < 21) || (new_rank1 > 0 && new_rank2 > 0));
    //@ assert(!(i < 100) || new_rank1 > 0);
    //@ assert(!(j < 21) || new_rank2 > 0);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    while (i < 100) { i = i+1; }
    while (j < 21) { j = j+3; }
    return 0;
}
