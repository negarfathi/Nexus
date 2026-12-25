#include <stdlib.h>

int twn03(int a, int b, int c) {
  if(a > 0) {
    while(c > 0) {
      a = a + c;
      c = c - 1;
    }
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = b*b - a;
    int new_rank2 = b;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    a = 5*a + c*c;
    b = 2*b;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a < b*b));
  }
  return 0;
}
