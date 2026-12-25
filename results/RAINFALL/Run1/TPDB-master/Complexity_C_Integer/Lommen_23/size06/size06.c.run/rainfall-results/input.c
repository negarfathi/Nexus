#include <stdlib.h>

int size06(int a, int b, int c) {
  if(a > 0) {
    int old_rank1, new_rank1;
    new_rank1 = c;
    while(c > 0) {
      old_rank1 = new_rank1;
      a = a + c;
      c = c - 1;
      new_rank1 = c;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(c > 0));
    }
    while(a < b*b) {
      a = a + c*c;
      b = b + 1;
      c = c + 1;
    }
    while(a > 0) {
      a = a - 1;
    }
  }
  return 0;
}
