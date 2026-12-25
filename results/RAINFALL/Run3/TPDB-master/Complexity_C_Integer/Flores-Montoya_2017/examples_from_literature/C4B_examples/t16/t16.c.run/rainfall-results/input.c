#include <stdlib.h>

void t16(int x, int y)
{
  int z;

  if(y < 0) return;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x - y;
  while (x > y) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    x -= y+1;
    z = 100 + 2*y;
    while (z > 0)
      z--;
    new_rank1 = x - y;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > y));
  }
}