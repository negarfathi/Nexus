#include <stdlib.h>

int twn16(int y) {
  int old_rank1;
  int new_rank1 = 42 - y;
  while(y <= 42 && y > 0) {
    old_rank1 = new_rank1;
    y = 2*y;
    new_rank1 = 42 - y;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y <= 42 && y > 0));
  }
  return 0;
}

