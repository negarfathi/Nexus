#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int c){
c = 1;
// >>> Infill Define <<<
int old_rank1;
int new_rank1 = c + ((x <= 100) ? (100 - x) : 0);
while (c > 0) {
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;
// >>> Infill Update End <<<
        if (x > 100) {
            x = x-10;
            c = c-1;
        } else {
            x = x+11;
            c = c+1;
        }
        new_rank1 = c + ((x <= 100) ? (100 - x) : 0);
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(c > 0));
    }
return 0;
}


