#include <stdlib.h>

int non_linear05(int x1, int x2) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = 2*x2 - 3*x1;
  int new_rank2 = x1;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  while(3*x1 < 2*x2 && x2 < 2*x1) {
    // >>> Infill Update Begin <<<
    int x1_ = x1;
    int x2_ = x2;
    x1 = 4*x1_ - x2_;
    x2 = 2*x1_ + x2_;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(3*x1 < 2*x2 && x2 < 2*x1));
  }
  return 0;
}
