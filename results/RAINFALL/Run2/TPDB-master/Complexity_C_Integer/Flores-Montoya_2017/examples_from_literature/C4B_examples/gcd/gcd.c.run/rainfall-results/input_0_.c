#include <stdlib.h>

/* gcd by substractions */
void gcd(int x, int y) {
  int old_rank1, old_rank2;
  int new_rank1 = x;
  int new_rank2 = y;
  while (x > 0 && y > 0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (x > y)
      x -= y;
    else
      y -= x;

    new_rank1 = x;
    new_rank2 = y;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x > 0 && y > 0));
  }
}

