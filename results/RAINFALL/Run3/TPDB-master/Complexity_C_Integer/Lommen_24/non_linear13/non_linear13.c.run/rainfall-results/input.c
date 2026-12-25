#include <stdlib.h>

int non_linear13(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(x1 > 0));
  while(x1 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x1 > 0));
    x1 = x1 - 1;
    x2 = 2*x2;
    new_rank1 = x1;
  }
  while(x3 < x2 && x3 > 0) {
    x2 = 2*x2;
    x3 = 3*x3;
  }
  return 0;
}
