#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y,int z){
c = 0;
// >>> Infill Define <<<
int old_rank1;
int new_rank1 = x - z;
while (x > z) {
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;

// inner loop
        while (y > z) {
            y = y - 1;
            c = c + 1;
        }
        c = c + 1;
        x = x - 1;
// >>> Infill Update End <<<
new_rank1 = x - z;
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > z));
    }
return 0;
}
