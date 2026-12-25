#include <stdlib.h>

int nondet();

int speedSingleSingle2(int n,int m)
{
  int x,y;
  if(n<0 || m <0) return 0;
  x=0;y=0;
  int old_rank1, new_rank1;
  new_rank1 = (n - x)+(m - y)+(n+m+1);
  while (nondet()>0)
  {
    old_rank1 = new_rank1;
    if (x<n) {x++;y++;} 
    else if (y<m) {x++;y++;}
    else break;
    new_rank1 = (n - x)+(m - y)+(n+m+1);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(nondet()>0));
  }
  return 0;
}
