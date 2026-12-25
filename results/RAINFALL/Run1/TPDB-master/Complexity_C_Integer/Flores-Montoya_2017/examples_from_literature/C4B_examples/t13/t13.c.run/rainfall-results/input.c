#include <stdlib.h>

int nondet();

void t13(int x, int y)
{
  int old_rank1;
  int new_rank1 = x;
  while (x > 0) {
    old_rank1 = new_rank1;
    x = x - 1;
    if (nondet() > 0)
      y = y + 1;
    else
      while (y > 0)
        y = y - 1;
    new_rank1 = x;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 0));
  }
}