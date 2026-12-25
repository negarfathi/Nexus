#include <stdlib.h>

int nondet();

int speedSingleSingle2(int n,int m)
{
  int x,y;
  if(n<0 || m <0) return 0;
  x=0;y=0;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (n > m ? n : m) - (x < y ? x : y);
  // >>> Infill Update Begin <<<
  while (nondet()>0)
  {
      old_rank1 = new_rank1;
      if (x<n) {x++;y++;} 
      else if (y<m) {x++;y++;}
      else break;
  // >>> Infill Update End <<<
  new_rank1 = (n > m ? n : m) - (x < y ? x : y);
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert((new_rank1 >= 0) || !(nondet()>0));
  }
  return 0;
}
