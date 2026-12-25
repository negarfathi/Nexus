#include <stdlib.h>

void t28(int x, int y)
{
  while (x > y) {
    x--;
    x += 1000;
    y += 1000;
  }

  while (y > 0)
    y--;

  int old_rank1;
  int new_rank1 = -x;

  while (x < 0)
  {
    old_rank1 = new_rank1;
    x++;
    new_rank1 = -x;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < 0));
  }
}