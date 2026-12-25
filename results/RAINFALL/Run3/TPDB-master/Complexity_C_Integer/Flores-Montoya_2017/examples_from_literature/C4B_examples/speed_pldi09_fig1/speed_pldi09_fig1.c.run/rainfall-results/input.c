#include <stdlib.h>

void speed_pldi09_fig1(int n)
{
  int x=0;
  int y=0;

  int old_rank1, old_rank2;
  int new_rank1 = (x < n) ? (n - x) : 0;
  int new_rank2 = y;
  for (;;) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (x < n) {
      y=y+1;
      x=x+1;
    } else if (y > 0)
      y=y-1;
    else
      break;

    new_rank1 = (x < n) ? (n - x) : 0;
    new_rank2 = y;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n || y > 0));
  }
}