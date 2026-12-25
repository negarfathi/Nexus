#include <stdlib.h>


int while2(int N){

  int i,j;
  i=N;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = i;
  while(i>0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    j=N;
    while(j>0)j--;
    i--;
    new_rank1 = i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
  }
  return 0;
}