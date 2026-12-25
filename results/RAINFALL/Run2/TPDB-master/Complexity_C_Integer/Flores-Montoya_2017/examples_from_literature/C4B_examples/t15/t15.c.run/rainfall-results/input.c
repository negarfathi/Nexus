#include <stdlib.h>



void t15(int x, int y)
{
  int z;

  if(y < 0) return;

  while (x>y) {
    x-=y+1;
// >>> Infill Define <<<
    for (z=y; z>0; z--)
// >>> Infill Update Begin <<<

      /* nothing */;
  }
}

