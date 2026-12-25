#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 2147483647 - i;
// >>> Infill Define End <<< (not needed)
    while(i <= 2147483647) {
// >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
// >>> Infill Update Begin End <<< (not needed)
        i = i+1;
// >>> Infill Update End <<<
        new_rank1 = 2147483647 - i;
// >>> Infill Update End End <<< (not needed)
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 2147483647));
// >>> Infill Assert <<<
    }
    
    return 0;
}


