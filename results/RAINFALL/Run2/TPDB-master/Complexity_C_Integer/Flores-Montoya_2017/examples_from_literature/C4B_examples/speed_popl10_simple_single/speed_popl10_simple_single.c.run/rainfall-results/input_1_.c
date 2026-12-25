#include <stdlib.h>

int nondet();

void speed_popl10_simple_single(int n)
{
  int x = 0;

  int old_rank1;
  int new_rank1 = n - x;
  //@ assert(new_rank1 >= 0 || !(x < n));

  while (x < n) {
    old_rank1 = new_rank1;

    if (nondet() > 0)
      x = x + 1;
    else
      x = x + 1;

    new_rank1 = n - x;

    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
}


