#include <stdlib.h>

int nondet();

void t10(int x, int y)
{
  int old_rank1;
  int new_rank1 = (x > y) ? (x - y) : 0;
  while (x > y) {
    old_rank1 = new_rank1;
    if (nondet() > 0)
      y = y + 1;
    else
      x = x - 1;
    new_rank1 = (x > y) ? (x - y) : 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > y));
  }
}

