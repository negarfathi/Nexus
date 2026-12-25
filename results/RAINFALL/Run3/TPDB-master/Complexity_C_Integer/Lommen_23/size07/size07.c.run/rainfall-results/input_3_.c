#include <stdlib.h>

int size07(int a, int b, int c, int d) {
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
    b = 3*b_ + c_;
    c = -6*b_ - 2*c_;
    d = d + 2*a*a;
    new_rank1 = a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  while(b + d > 0) {
    b = b - 1;
    d = d - 1;
  }
  return 0;
}

