#include <stdlib.h>

int catmouse(int m,int n){

  int x;
  x=0;
  
// >>> Infill Define <<<
  while(x<=n)
// >>> Infill Update Begin <<<

    {
      if (x<=m) ++x;
      else --x;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
  
  return 0;
}