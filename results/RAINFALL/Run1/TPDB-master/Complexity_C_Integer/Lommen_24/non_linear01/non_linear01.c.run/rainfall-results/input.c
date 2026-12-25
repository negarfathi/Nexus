#include <stdlib.h>

int non_linear01(int x1, int x2, int x3, int x4, int x5) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x5 - x4*x4 + x3*x3*x3*x3*x3;
  int new_rank2 = x4*x4;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  int x1_ = x1;
  int x2_ = x2;
  x1 = 3*x1_ + 2*x2_;
  x2 = -5*x1_ -3*x2_;
  x4 = -2*x4;
  x5 = 3*x5 + x3*x3;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0));
  return 0;
}
