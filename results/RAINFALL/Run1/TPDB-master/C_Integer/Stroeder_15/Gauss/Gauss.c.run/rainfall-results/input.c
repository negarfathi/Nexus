#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int n;
    int sum;
    n = __VERIFIER_nondet_int();
    sum = 0;
    
// >>> Infill Define <<<
    //@ assert(n >= 0);
    int old_rank1;
    int new_rank1 = n;
// >>> Infill Update Begin <<<

        old_rank1 = new_rank1;
        sum = sum + n;
        n = n - 1;
        new_rank1 = n;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(n != 0));
    }

    return 0;
}
