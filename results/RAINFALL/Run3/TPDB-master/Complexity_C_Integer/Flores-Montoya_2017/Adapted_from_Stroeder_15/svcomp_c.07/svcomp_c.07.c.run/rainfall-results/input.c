#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int i,int j,int k,int tmp){
c = 0;
// >>> Infill Define <<<
int old_rank1;
int new_rank1 = (k - j) + (100 - i);
while ((i <= 100) && (j <= k)) {
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;

        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        c = c + 1;
// >>> Infill Update End <<<
new_rank1 = (k - j) + (100 - i);
// >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    }
return 0;
}

