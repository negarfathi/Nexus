#include <stdlib.h>

void t20(int x, int y)
{
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  int old_rank2, new_rank2;
  new_rank1 = y - x;
  new_rank2 = x - y;
  while (x < y)
  // >>> Infill Update Begin <<<
  {
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x++;
    // >>> Infill Update End <<<
    new_rank1 = y - x;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < y));
  }
  while (y < x)
  // >>> Infill Update Begin <<<
  {
    new_rank2 = x - y;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    y++;
    // >>> Infill Update End <<<
    new_rank2 = x - y;
    // >>> Infill Assert <<<
    //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
    //@ assert(new_rank2 >= 0 || !(y < x));
  }
}