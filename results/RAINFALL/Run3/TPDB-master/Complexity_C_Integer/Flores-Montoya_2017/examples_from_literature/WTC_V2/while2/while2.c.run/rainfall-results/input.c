#include <stdlib.h>


int while2(int N){

  int i,j;
  i=N;
  int old_rank1;
  int new_rank1 = i;
  while(i>0) {
    old_rank1 = new_rank1;
    j=N;
    while(j>0)j--;
    i--;
    new_rank1 = i;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i>0));
  }
  return 0;
}
