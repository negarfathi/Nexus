#include <stdlib.h>

int non_linear04(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x1 + x2 - x3;
  int new_rank2 = x3;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  while((x3 < x1 || x3 < x2) && x3 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x1 = 2*x1;
    x2 = 3*x2;
    x3 = 4*x3;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    new_rank1 = x1 + x2 - x3;
    new_rank2 = x3;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x3 < x1 || x3 < x2));
  }
  return 0;
}
