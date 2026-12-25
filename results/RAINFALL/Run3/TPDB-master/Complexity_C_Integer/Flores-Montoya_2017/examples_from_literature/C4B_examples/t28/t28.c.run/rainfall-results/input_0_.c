#include <stdlib.h>

void t28(int x, int y)
{
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x - y;
  while (x > y) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x--;
    x += 1000;
    y += 1000;
    new_rank1 = x - y;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > y));
  }

  while (y > 0)
    y--;
  while (x < 0)
    x++;
}

