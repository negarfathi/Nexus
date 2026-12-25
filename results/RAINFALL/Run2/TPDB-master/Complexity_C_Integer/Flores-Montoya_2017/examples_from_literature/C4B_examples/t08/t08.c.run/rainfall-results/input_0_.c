#include <stdlib.h>

void t08(int y, int z)
{
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = z - y;
  while (z>y) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    y=y+1;
    new_rank1 = z - y;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(z>y));
  }
  while (y>2) {
    y=y-3;
  }
}

