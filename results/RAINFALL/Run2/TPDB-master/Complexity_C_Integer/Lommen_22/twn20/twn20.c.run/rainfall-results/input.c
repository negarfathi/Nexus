#include <stdlib.h>

int twn20(int a, int b, int c) {
  if(c > 0) {
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = b - a*a - c*c*c*c*c;
    // >>> Infill Update Begin <<<
    while(a*a + c*c*c*c*c < b && a != 0) {
      old_rank1 = new_rank1;
      // >>> Infill Update End <<<
      a = 4*a;
      b = 9*b - 8*c*c*c;
      c = c;
      new_rank1 = b - a*a - c*c*c*c*c;
      // >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(a*a + c*c*c*c*c < b && a != 0));
    }
  }
  return 0;
}
