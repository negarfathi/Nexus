#include <stdlib.h>

void speed_popl10_fig2_1(int x, int y, int n, int m)
{
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = m - y;
  int new_rank2 = n - x;
  while (n>x) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (m>y)
      y = y+1;
    else
      x = x+1;
    // >>> Infill Assert <<<
    new_rank1 = m - y;
    new_rank2 = n - x;
    //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
    //@ assert(new_rank2 >= 0 || !(n > x));
  }
}

