#include <stdlib.h>

int size14(int a, int b) {
  b = 2;
  int old_rank1;
  int new_rank1 = a;
  while(a > 0) {
    old_rank1 = new_rank1;
    a = a - 1;
    b = b*b;
    new_rank1 = a;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}


