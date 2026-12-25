#include <stdlib.h>

int size04(int a, int b, int c, int d) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = a;
  while(a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = a - 1;
    int b_ = b;
    int c_ = c;
    b = 3*b_ + 2*c_;
    c = -5*b_ -3*c_;
    d = a*a + d;
    new_rank1 = a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  while(b + c + d > 0) {
    b = b - 1;
    c = c - 1;
    d = d - 1;
  }
  return 0;
}


