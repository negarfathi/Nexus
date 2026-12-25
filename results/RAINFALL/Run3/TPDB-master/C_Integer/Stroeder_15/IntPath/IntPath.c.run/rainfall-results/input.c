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
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x == y));
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x + y;
    while (x == y) { }
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    new_rank1 = x + y;
// >>> Infill Update End <<<
    
    return 0;
}
