#include <stdlib.h>

void t30(int x, int y)
{
  int t=0;

  int old_rank1;
  int new_rank1 = x + y + (x>=0?x:-x) + (y>=0?y:-y);
  while (x>0) {
    old_rank1 = new_rank1;

    x--;
    t=x, x=y, y=t;

    new_rank1 = x + y + (x>=0?x:-x) + (y>=0?y:-y);

    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 0));
  }
}

