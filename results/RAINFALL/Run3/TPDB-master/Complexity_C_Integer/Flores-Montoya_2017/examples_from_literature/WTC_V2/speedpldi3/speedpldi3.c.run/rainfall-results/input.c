#include <stdlib.h>

void speedpldi3(int m, int n){
  int i, j;
  if(m <= 0) return;
  if(n <= m) return;
  i=0;
  j=0;
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - i;
  int new_rank2 = m - j;
  while(i<n)
  // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if(j<m) ++j;
    else {
      j = 0;
      ++i;
  // >>> Infill Update End <<<
    new_rank1 = n - i;
    new_rank2 = m - j;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < n));
    }
}