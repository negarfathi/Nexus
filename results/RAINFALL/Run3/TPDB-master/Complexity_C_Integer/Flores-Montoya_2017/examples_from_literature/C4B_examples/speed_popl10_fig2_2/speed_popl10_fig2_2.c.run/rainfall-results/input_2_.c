#include <stdlib.h>

void speed_popl10_fig2_2(int x, int z, int n)
{
  int old_rank1, old_rank2;
  int new_rank1 = (n - x > 0) ? (n - x) : 0;
  int new_rank2 = (n - z > 0) ? (n - z) : 0;
  while (x < n) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if (z > x)
      x = x + 1;
    else
      z = z + 1;
    new_rank1 = (n - x > 0) ? (n - x) : 0;
    new_rank2 = (n - z > 0) ? (n - z) : 0;
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
  }
}

