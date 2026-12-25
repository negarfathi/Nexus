#include <stdlib.h>

int size01(int a, int b, int c, int d) {
  int old_rank1, new_rank1;
  new_rank1 = a;
  while(a > 0) {
    old_rank1 = new_rank1;
    a = a - 1;
    int b_ = b;
    int c_ = c;
    b = 3*b_ + 2*c_;
    c = -5*b_ -3*c_;
    d = a*a + d;
    new_rank1 = a;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  return 0;
}
