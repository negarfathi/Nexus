#include <stdlib.h>

int twn02(int a, int b, int c) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (a < b*b && a > 0) ? 1 : 0;
  while(a < b*b && a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    a = 5*a + c*c;
    b = 2*b;
    // >>> Infill Update End <<<
    new_rank1 = (a < b*b && a > 0) ? 1 : 0;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a < b*b && a > 0));
  }
  return 0;
}

