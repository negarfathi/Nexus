#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = 0;
    j = 5;
    
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 100 - i;
    int new_rank2 = 21 - j;
    //@ assert(new_rank1 >= 0 || !(i < 100));
    //@ assert(new_rank2 >= 0 || !(j < 21));
    
    while (i < 100) { i = i+1; }
    
    // >>> Infill Update Begin <<<
    
    while (j < 21) { j = j+3; }
    
    return 0;
}
