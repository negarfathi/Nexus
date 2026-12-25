#include <stdlib.h>

int non_linear13(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  int old_rank2, new_rank2;
  // >>> Infill Define End <<<
  new_rank1 = x1;
  while(x1 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x1 = x1 - 1;
    x2 = 2*x2;
    // >>> Infill Update Begin <<<
    // (no additional updates needed for this loop)
    // >>> Infill Update End <<<
    new_rank1 = x1;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x1 > 0));
    // >>> Infill Assert End <<<
  }
  new_rank2 = x2 - x3;
  while(x3 < x2 && x3 > 0) {
    // >>> Infill Update Begin <<<
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x2 = 2*x2;
    x3 = 3*x3;
    // >>> Infill Update Begin <<<
    // (no additional updates needed for this loop)
    // >>> Infill Update End <<<
    new_rank2 = x2 - x3;
    // >>> Infill Assert <<<
    //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
    //@ assert(new_rank2 >= 0 || !(x3 < x2 && x3 > 0));
    // >>> Infill Assert End <<<
  }
  return 0;
}
