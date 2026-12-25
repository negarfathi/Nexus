#include <stdlib.h>

int twn02(int a, int b, int c) {
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = b*b - a;
  while(a < b*b && a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = 5*a + c*c;
    b = 2*b;
    new_rank1 = b*b - a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a < b*b && a > 0));
  }
  return 0;
}
