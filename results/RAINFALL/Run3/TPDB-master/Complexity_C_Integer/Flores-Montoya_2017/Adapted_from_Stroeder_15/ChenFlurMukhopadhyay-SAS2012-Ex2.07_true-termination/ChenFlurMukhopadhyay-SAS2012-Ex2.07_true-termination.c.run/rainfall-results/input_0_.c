#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 // >>> Infill Define <<<
 int old_rank1;
 int new_rank1 = y - x;
 while (x > 0 && x < y) {
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // >>> Infill Update End <<<
  x = 2*x;
  y = y + 1;
  new_rank1 = y - x;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(x > 0 && x < y));
 }
 return 0;
}

