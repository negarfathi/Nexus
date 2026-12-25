#include <stdlib.h>

int non_linear02(int x1, int x2, int x3, int x4, int x5) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x4*x4 - x3*x3*x3*x3*x3 + x5;
  while(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x1 = -1*x1;
    x2 = -1*x2;
    x4 = 4*x4;
    x5 = 9*x5 + x3*x3;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0));
  }
  return 0;
}
