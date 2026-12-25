#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int non_linear16(int x1, int x2, int y1, int y2) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x1 - x2;
  int new_rank2 = x1;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x2 < x1 && x2 > 0));
  while(x2 < x1 && x2 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x2 < x1 && x2 > 0));
    x1 = 2*x1;
    x2 = 3*x2;
    new_rank1 = x1 - x2;
    new_rank2 = x1;
  }
  int t = __VERIFIER_nondet_int();
  while(y1 > 0 && t > 0) {
    y1 = y1 + y2;
    y2 = y2 - t;
    t = __VERIFIER_nondet_int();
  }
  return 0;
}
