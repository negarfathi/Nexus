#include <stdlib.h>

void speed_popl10_simple_multiple(int n, int m)
{
  int x = 0;
  int y = 0;

  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = (m - y >= 0) ? (m - y) : 0;
  while (x < n) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (y < m)
      y = y + 1;
    else
      x = x + 1;
    new_rank1 = n - x;
    new_rank2 = (m - y >= 0) ? (m - y) : 0;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
  }
}

