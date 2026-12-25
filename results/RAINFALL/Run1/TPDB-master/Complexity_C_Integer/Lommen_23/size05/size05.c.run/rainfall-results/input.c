#include <stdlib.h>

int size05(int a, int b, int c) {
  while(a > 0 && c != 0) {
    a = a - b*b;
    b = b + c*c;
  }
  int old_rank1, new_rank1 = b;
  while(b > 0) {
    old_rank1 = new_rank1;
    b = b - 1;
    new_rank1 = b;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(b > 0));
  }
  return 0;
}
