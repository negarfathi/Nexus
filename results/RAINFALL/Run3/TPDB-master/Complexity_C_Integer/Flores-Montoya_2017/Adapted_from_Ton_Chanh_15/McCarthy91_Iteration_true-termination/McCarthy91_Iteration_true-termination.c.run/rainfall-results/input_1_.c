#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int n){
c = 1;
// >>> Infill Define <<<
int old_rank1;
int new_rank1 = c + ((n > 100) ? 0 : (100 - n));
while (c > 0) {
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;

    if (n > 100) {
      n = n - 10;
      c = c - 1;
    } else {
      n = n + 11;
      c = c + 1;
    }
// >>> Infill Update End <<<
new_rank1 = c + ((n > 100) ? 0 : (100 - n));
// >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(c > 0));
  }
return 0;
}

