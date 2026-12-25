#include <stdlib.h>

int twn02(int a, int b, int c) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = b;                     // first component: b
  int new_rank2 = a;                     // second component: a
  // >>> Infill Update Begin <<<
  while (a < b*b && a > 0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    a = 5*a + c*c;
    b = 2*b;

    new_rank1 = b;
    new_rank2 = a;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a < b*b && a > 0));
  }
  // >>> Infill Update End <<<
  return 0;
}
