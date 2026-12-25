#include <stdlib.h>

void t19(int i, int k)
{
  while (i > 100)
    i--;
  i=i+k+50;
  int old_rank1, new_rank1 = i;
  while (i >= 0)
  {
    old_rank1 = new_rank1;
    i--;
    new_rank1 = i;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i >= 0));
  }
}