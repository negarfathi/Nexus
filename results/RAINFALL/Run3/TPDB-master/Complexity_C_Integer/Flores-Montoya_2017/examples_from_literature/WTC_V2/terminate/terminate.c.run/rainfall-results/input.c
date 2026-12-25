#include <stdlib.h>

void terminate(int i,int j,int k){
  int  ell;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = k - j + 100 - i;
  while(i <= 100 && j <= k){
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    ell = i;
    i = j;
    j = ell+1;
    k--;
    new_rank1 = k - j + 100 - i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
  }
}

