#include <stdlib.h>

int size07(int a, int b, int c, int d) {
  while(a > 0) {
    a = a - 1;
    int b_ = b;
    int c_ = c;
    b = 3*b_ + c_;
    c = -6*b_ - 2*c_;
    d = d + 2*a*a;
  }
  int old_rank1;
  int new_rank1 = b + d;
  while(b + d > 0) {
    old_rank1 = new_rank1;
    b = b - 1;
    d = d - 1;
    new_rank1 = b + d;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(b + d > 0));
  }
  return 0;
}
