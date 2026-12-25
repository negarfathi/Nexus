#include <stdlib.h>

int twn01(int a, int b) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (a > 0) ? (b / a) : 0;
  while(a < b && a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    a = 3*a;
    b = 2*b;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a < b && a > 0));
  }
  return 0;
}
