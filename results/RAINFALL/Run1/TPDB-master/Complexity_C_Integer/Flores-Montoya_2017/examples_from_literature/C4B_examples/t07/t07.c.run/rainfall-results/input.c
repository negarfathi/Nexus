#include <stdlib.h>

void t07(int x, int y)
{
  while (x>0) {
    x=x-1;
    y=y+2;
  }
  int old_rank1, new_rank1;
  new_rank1 = y;
  while (y>0) {
    old_rank1 = new_rank1;
    y=y-1;
    new_rank1 = y;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y>0));
  }
  int old_rank2, new_rank2;
  new_rank2 = y;
  while (y>0) {
    y=y-1;
  }
}