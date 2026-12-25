#include <stdlib.h>

int twn20(int a, int b, int c) {
  if(c > 0) {
    int old_rank1;
    int new_rank1 = (a != 0) ? b / (a*a) : 0;
    while(a*a + c*c*c*c*c < b && a != 0) {
      old_rank1 = new_rank1;
      a = 4*a;
      b = 9*b - 8*c*c*c;
      c = c;
      new_rank1 = b / (a*a);
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(a*a + c*c*c*c*c < b && a != 0));
    }
  }
  return 0;
}
