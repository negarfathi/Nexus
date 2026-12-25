#include <stdlib.h>

int speedDis2(int x,int z,int n){
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = (n - x) + ((n - z > 0) ? (n - z) : 0);
  while (x<n)
  // >>> Infill Update Begin <<<
  {
    old_rank1 = new_rank1;
    if (z>x) x++;
    else z++;
  // >>> Infill Update End <<<
    new_rank1 = (n - x) + ((n - z > 0) ? (n - z) : 0);
  // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }

  return 0;
}
