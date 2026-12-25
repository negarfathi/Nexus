#include <stdlib.h>

int twn04(int a, int b, int c, int d, int e) {
  if(d > 0) {
    a = d;
    b = e;
    while(c > 0) {
      // >>> Infill Define <<<
      int old_rank1, old_rank2;
      int new_rank1 = b*b - a;
      int new_rank2 = a;
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      // >>> Infill Update End <<<
      a = 5*a + c*c;
      b = 2*b;
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(a < b*b && a > 0));
      // >>> End of Infill Assert <<<
      new_rank1 = b*b - a;
      new_rank2 = a;
    }
    a = d;
    b = e;
    c = c - 1;
  }
  return 0;
}
