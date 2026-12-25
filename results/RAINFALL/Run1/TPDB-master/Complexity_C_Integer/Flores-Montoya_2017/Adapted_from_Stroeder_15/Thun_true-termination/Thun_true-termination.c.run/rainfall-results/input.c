#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
 // >>> Infill Define <<<
 int old_rank1, old_rank2;
 int new_rank1, new_rank2;
 new_rank1 = x - (y >= 0 ? y : -y);
 new_rank2 = 1;
 while (x >= 0) {
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  x = x + y;
  y = (-2)*y - 1;
  // >>> Infill Assert <<<
  new_rank1 = x - (y >= 0 ? y : -y);
  new_rank2 = 1;
  //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
  //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert(new_rank2 >= 0 || !(x >= 0));
 }
 return 0;
}
