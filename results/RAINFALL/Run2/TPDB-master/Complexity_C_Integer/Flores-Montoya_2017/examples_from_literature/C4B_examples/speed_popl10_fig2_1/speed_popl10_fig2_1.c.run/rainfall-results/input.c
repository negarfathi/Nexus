#include <stdlib.h>

void speed_popl10_fig2_1(int x, int y, int n, int m)
{
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = (m > y) ? (m - y) : 0;
  while (n > x) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (m > y)
      y = y + 1;
    else
      x = x + 1;
    // >>> Infill Assert <<<
    new_rank1 = n - x;
    new_rank2 = (m > y) ? (m - y) : 0;
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(n > x));
  }
}

