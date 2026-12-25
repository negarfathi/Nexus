#include <stdlib.h>

int twn09(int a, int b, int c) {
  if(a > 0) {
    int old_rank1;
    int new_rank1 = c;
    while(c > 0) {
      old_rank1 = new_rank1;
      a = a + c;
      c = c - 1;
      new_rank1 = c;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(c > 0));
    }
    if(c <= 0) {
        while(a < b*b) {
            c = -2*b;
            a = 5*a;
            c = b + c;
            a = a + c*c*c*c;
            b = 2*b;
            c = b + c;
        }
    }
  }
  return 0;
}


