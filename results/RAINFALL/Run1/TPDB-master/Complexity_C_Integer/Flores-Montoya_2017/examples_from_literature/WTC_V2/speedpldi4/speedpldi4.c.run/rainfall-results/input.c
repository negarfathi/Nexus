#include <stdlib.h>

void speedpldi4(int m, int n){
  int i;

  if(m <= 0) return;
  if(n <= m) return;
  i=n;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = i;
  while(i>0)
  // >>> Infill Update Begin <<<
  {
    old_rank1 = new_rank1;
    if(i<m)
      --i;
    else
      i -= m;
    new_rank1 = i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i>0));
  }
}