#include <stdlib.h>

int non_linear18(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x3;
  while(x3 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    int x1_ = x1;
    int x2_ = x2;
    x1 = x1_ + 2*x2_;
    x2 = 3*x1_ + 4*x2_;
    x3 = x3 - 1;
    new_rank1 = x3;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x3 > 0));
  }
  while(x1 > 0) {
    x1 = x1 - 1;
  }
  return 0;
}

