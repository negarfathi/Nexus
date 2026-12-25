#include <stdlib.h>

void speed_popl10_fig2_2(int x, int z, int n)
{
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = n - z;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  if (z > x)
    x = x + 1;
  else
    z = z + 1;
  // >>> Infill Assert <<<
  //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
  //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x < n));
  // Update ranking variables for next iteration
  new_rank1 = n - x;
  new_rank2 = n - z;
}
