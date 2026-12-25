#include <stdlib.h>

void jama_ex7(int n,int m){
int i,j;
// >>> Infill Define <<<
int old_rank1, old_rank2;
int new_rank1, new_rank2;
if (n < 1 || m < 1) return;
new_rank1 = n;
new_rank2 = m;
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;
old_rank2 = new_rank2;
// >>> Infill Update End <<<
  for(j=m;j>=1;j--)
    ;
  new_rank1 = i;
  new_rank2 = j;
  // >>> Infill Assert <<<
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i >= 1));
}
