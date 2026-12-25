#include <stdlib.h>

int nondet();

int speedSingleSingle2(int n,int m)
{
  int x,y;
  if(n<0 || m <0) return 0;
  x=0;y=0;
  // >>> Infill Define <<<
  while (nondet()>0)
  // >>> Infill Update Begin <<<
    {
      if (x<n) {x++;y++;} 
      else if (y<m) {x++;y++;}
      else break;
  // >>> Infill Update End <<<
  // >>> Infill Assert <<<
    }
  return 0;
}