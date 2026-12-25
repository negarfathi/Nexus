#include <stdlib.h>

void t47(int n)
{
  int flag = 1;

  int old_rank1, old_rank2;
  int new_rank1 = (n>0? n:0);
  int new_rank2 = flag;

  while (flag>0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (n>0) {
      n--;
      flag=1;
    } else
      flag=0;

    new_rank1 = (n>0? n:0);
    new_rank2 = flag;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(flag > 0));
  }
}

