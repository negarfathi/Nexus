#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int x;
    int y;
    i = __VERIFIER_nondet_int();
    x = 0;
    y = 0;
    
    if (i > 10) {
        x = 1;
    } else {
        y = 1;
    }
    // >>> Infill Update End <<<
    int temp_rank1 = (x == y) ? 1 : 0;
    // >>> Infill Assert <<<
    //@ assert(temp_rank1 >= 0 || !(x == y));
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1;
    new_rank1 = temp_rank1;
    while (x == y) { }
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    
    return 0;
}
