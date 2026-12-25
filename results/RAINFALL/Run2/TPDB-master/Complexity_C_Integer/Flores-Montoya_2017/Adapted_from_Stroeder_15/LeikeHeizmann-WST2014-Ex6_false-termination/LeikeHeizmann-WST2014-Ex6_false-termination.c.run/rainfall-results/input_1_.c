#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
 // >>> Infill Define <<<
 int old_rank1;
 int new_rank1 = a + b;
 while (a >= 1 && b >= 1) {
  // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    a = 2*a;
    b = 3*b;
  // >>> Infill Update End <<<
    new_rank1 = a + b;
  // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a >= 1 && b >= 1));
  }
 return 0;
}


