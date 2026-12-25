#include <stdlib.h>


int speedDis2(int x,int z,int n){
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = n - z;
  while (x<n)
  // >>> Infill Update Begin <<<
  {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if (z>x) x++;
    else z++;
  // >>> Infill Update End <<<
    new_rank1 = n - x;
    new_rank2 = n - z;
  // >>> Infill Assert <<<
    //@ UAutomizer assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ UAutomizer assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
  }
  return 0;
}