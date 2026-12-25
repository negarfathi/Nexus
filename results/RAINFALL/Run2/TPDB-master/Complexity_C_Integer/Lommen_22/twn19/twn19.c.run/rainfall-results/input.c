#include <stdlib.h>

int twn19(int a, int b, int c) {
  if(c > 0) {
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 0;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    a = -2*a;
    b = 3*b - 2*c*c*c;
    c = c;
    // >>> Infill Update End <<<
    new_rank1 = b / (a*a) - c*c*c + c*c*c*c*c;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a*a + c*c*c*c*c < b && a != 0));
  }
  return 0;
}
