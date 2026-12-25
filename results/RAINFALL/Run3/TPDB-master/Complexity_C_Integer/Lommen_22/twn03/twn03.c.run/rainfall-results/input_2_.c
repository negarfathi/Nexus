#include <stdlib.h>

int twn03(int a, int b, int c) {
  if(a > 0) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = c;
    while(c > 0) {
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      // >>> Infill Update End <<<
      a = a + c;
      c = c - 1;
      new_rank1 = c;
      // >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(c > 0));
    }
    while(a < b*b) {
      a = 5*a + c*c;
      b = 2*b;
    }
  }
  return 0;
}


