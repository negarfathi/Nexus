#include <stdlib.h>


int speedNestedMultipleDep(int n,int m)
{
  int x,y;
  x=0;
  int old_rank1;
  int new_rank1 = n - x;
  while (x<n)
  {
      old_rank1 = new_rank1;
      y=0;x++;
      while (y<m) y++ ;
      new_rank1 = n - x;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x < n));
  };
  return 0;
}