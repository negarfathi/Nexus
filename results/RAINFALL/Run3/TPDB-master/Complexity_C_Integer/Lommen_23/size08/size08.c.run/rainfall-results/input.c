#include <stdlib.h>

int size08(int a, int b, int c) {
  if (c < 0) {
    int old_rank1, new_rank1 = a + b*b;
    while(a + b*b > 0) {
      old_rank1 = new_rank1;
      a = a + b*b*c;
      b = b - 2*c*c;
      c = c;
      new_rank1 = a + b*b;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(a + b*b > 0));
    }
  }
  b = b*b;
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}
