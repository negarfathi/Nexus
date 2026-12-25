#include <stdlib.h>

/*exmini*/

int exmini (int i,int j,int k)
{
  int tmp;

  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (100 - i) + (k - j);
  // >>> Infill Update Begin <<<
  while(i<=100 && j<=k){
    old_rank1 = new_rank1;

    tmp = i;
    i=j;
    j=tmp+1;
    k=k-1;
    // >>> Infill Update End <<<
    new_rank1 = (100 - i) + (k - j);
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
  }

  return 0;
}


