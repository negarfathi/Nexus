#include <stdlib.h>



void t07(int x, int y)
{
  while (x>0) {
    x=x-1;
    y=y+2;
  }
// >>> Infill Define <<<
  while (y>0) {
// >>> Infill Update Begin <<<

    y=y-1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
  }
// >>> Infill Define <<<
  while (y>0) {
    y=y-1;
  }
}

