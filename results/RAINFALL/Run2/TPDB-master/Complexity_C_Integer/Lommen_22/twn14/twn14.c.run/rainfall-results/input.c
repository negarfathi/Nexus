#include <stdlib.h>

int twn14(int a, int b, int c, int d, int e) {
  int old_rank1;
  int new_rank1 = a;
  while(a > 0) {
    old_rank1 = new_rank1;
    b = a;
    c = e;
    if(d > 0) {
      while (b != 0 && b*b + d*d*d*d*d < c) {
        b = -2*b;
        c = 3*c - d*d*d;
      }
    }
    a = a - 1;
    new_rank1 = a;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  return 0;
}
