#include <stdlib.h>

int speedNestedMultipleDep(int n,int m)
{
  int x,y;
  x=0;
  while (x<n)
    {
      y=0;x++;
// >>> Infill Define <<<
      int old_rank1, old_rank2;
      int new_rank1 = n - x;
      int new_rank2 = m - y;
// >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      new_rank1 = n - x;
      new_rank2 = m - y;
      //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
      //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0) || !(x < n));
      //@ assert((new_rank2 >= 0) || !(y < m));
    };
  return 0;
}
