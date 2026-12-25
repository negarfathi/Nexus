#include <stdlib.h>

int non_linear07(int y1, int y2, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = (y1 + 2*y2 - x3) > 0 ? (y1 + 2*y2 - x3) : 0;
  int new_rank2 = (x2 - x3) > 0 ? (x2 - x3) : 0;
  while((x3 < y1 + 2*y2 || x3 < x2) && x3 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    int y1_ = y1;
    int y2_ = y2;
    y1 = 2*y1_*y1_ + 2*y1_;
    y2 = 2*y2_ - y1_*y1_;
    x2 = 3*x2;
    x3 = 4*x3;
    // >>> Infill Assert <<<
    new_rank1 = (y1 + 2*y2 - x3) > 0 ? (y1 + 2*y2 - x3) : 0;
    new_rank2 = (x2 - x3) > 0 ? (x2 - x3) : 0;
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert(new_rank1 >= 0 && new_rank2 >= 0);
    //@ assert((new_rank1 > 0 || new_rank2 > 0) || !(x3 < y1 + 2*y2 || x3 < x2));
  }
  return 0;
}
