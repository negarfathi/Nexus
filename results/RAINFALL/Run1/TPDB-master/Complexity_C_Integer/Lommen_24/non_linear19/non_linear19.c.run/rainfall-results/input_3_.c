#include <stdlib.h>

int non_linear19(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (x2 > 0) ? (3*x1)/x2 : 0;
  while(x2 < x1 && x2 > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    x1 = 2*x1;
    x2 = 3*x2;
    x3 = x3*x3;
    // >>> Infill Update End <<<
    new_rank1 = (x2 > 0) ? (3*x1)/x2 : 0;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x2 < x1 && x2 > 0));
  }
  while(0 < x3) {
    x3 = x3 - 1;
  }
  return 0;
}

