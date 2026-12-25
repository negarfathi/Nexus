#include <stdlib.h>

int size14(int a, int b) {
  b = 2;
  while(a > 0) {
    a = a - 1;
    b = b*b;
  }
  int old_rank1;
  int new_rank1 = b;
  while(b > 0) {
    old_rank1 = new_rank1;
    b = b - 1;
    new_rank1 = b;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(b > 0));
  }
  return 0;
}
