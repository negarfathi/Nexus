#include <stdlib.h>

int non_linear04(int x1, int x2, int x3) {
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = x3 - (x1 > x2 ? x1 : x2);
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // >>> Infill Update End <<<
  x1 = 2*x1;
  x2 = 3*x2;
  x3 = 4*x3;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(x3 < x1 || x3 < x2));
  return 0;
}
