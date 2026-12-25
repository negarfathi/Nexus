#include <stdlib.h>

int size08(int a, int b, int c) {
  if (c < 0) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = a + b*b;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = a + b*b*c;
    b = b - 2*c*c;
    c = c;
    new_rank1 = a + b*b;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a + b*b > 0));
  }
  b = b*b;
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}
