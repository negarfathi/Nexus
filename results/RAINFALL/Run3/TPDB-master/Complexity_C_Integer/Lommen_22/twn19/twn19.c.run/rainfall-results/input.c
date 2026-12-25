#include <stdlib.h>

int twn19(int a, int b, int c) {
  if(c > 0) {
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = b - a*a - c*c*c*c*c;
    int new_rank2 = a*a;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while(a*a + c*c*c*c*c < b && a != 0) {
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      // >>> Infill Update End <<<
      a = -2*a;
      b = 3*b - 2*c*c*c;
      c = c;
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      // >>> Infill Update End <<<
      new_rank1 = b - a*a - c*c*c*c*c;
      new_rank2 = a*a;
      // >>> Infill Assert <<<
      //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a*a + c*c*c*c*c < b && a != 0));
    }
  }
  return 0;
}
