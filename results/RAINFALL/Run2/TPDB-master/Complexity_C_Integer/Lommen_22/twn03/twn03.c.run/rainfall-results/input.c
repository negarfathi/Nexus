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
    int new_rank2 = a;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a < b*b));
    a = 5*a + c*c;
    b = 2*b;
    new_rank1 = b*b - a;
    new_rank2 = a;
  }
  return 0;
}
