#include <stdlib.h>

void t15(int x, int y)
{
  int z;

  if(y < 0) return;

// >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = x - y;
// >>> Infill Update Begin <<<
  while (x>y) {
    old_rank1 = new_rank1;

    x-=y+1;
    for (z=y; z>0; z--)
      /* nothing */;

// >>> Infill Update End <<<
    new_rank1 = x - y;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > y));
  }
}