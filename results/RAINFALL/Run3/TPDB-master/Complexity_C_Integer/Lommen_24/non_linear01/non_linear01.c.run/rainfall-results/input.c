#include <stdlib.h>

int non_linear01(int x1, int x2, int x3, int x4, int x5) {
  int old_rank1;
  int new_rank1 = x5 - x4*x4 + x3*x3*x3*x3*x3;
  while(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0) {
    old_rank1 = new_rank1;
    int x1_ = x1;
    int x2_ = x2;
    x1 = 3*x1_ + 2*x2_;
    x2 = -5*x1_ -3*x2_;
    x4 = -2*x4;
    x5 = 3*x5 + x3*x3;
    new_rank1 = x5 - x4*x4 + x3*x3*x3*x3*x3;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0));
  }
  return 0;
}

