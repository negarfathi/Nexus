#include <stdlib.h>

int size02(int a, int b, int c, int d) {
  while(a > 0) {
    a = a - 1;
    int b_ = b;
    int c_ = c;
    b = 3*b_ + 2*c_;
    c = -5*b_ -3*c_;
    d = a*a + d;
  }
  int old_rank1;
  int new_rank1 = b + c;
  while(b + c > 0) {
    old_rank1 = new_rank1;
    b = b - 1;
    c = c - 1;
    new_rank1 = b + c;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(b + c > 0));
  }
  return 0;
}
