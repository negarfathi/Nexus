#include <stdlib.h>

void t08(int y, int z)
{
  while (z>y) {
    y=y+1;
  }
  int old_rank1;
  int new_rank1 = y - 2;
  while (y>2) {
    old_rank1 = new_rank1;
    y=y-3;
    new_rank1 = y-2;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y > 2));
  }
}