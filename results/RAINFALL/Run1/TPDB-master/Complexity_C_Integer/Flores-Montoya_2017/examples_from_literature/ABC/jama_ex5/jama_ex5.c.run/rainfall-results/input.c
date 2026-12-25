#include <stdlib.h>

void jama_ex5(int n){
int i,j;
// >>> Infill Define <<<
int old_rank1, old_rank2;
int new_rank1 = n;
int new_rank2 = 0;
// >>> Infill Update Begin <<<
{
  old_rank1 = new_rank1 + 2;
  old_rank2 = new_rank2;
  for(j=0;j<=n;j=j+2)
    ;
  new_rank1 = n - i;
  new_rank2 = 0;
}
// >>> Infill Update End <<<
  //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
  //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i <= n));
}
