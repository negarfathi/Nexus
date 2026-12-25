#include <stdlib.h>

int nondet();

void t10(int x, int y)
{
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x - y;
  // >>> Infill Define End <<<
  while (x > y) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    if (nondet() > 0)
      y = y + 1;
    else
      x = x - 1;
    new_rank1 = x - y;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > y));
  }
}


