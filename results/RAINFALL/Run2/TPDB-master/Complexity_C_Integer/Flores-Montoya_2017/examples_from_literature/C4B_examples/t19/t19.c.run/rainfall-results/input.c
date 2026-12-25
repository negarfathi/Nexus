#include <stdlib.h>

void t19(int i, int k)
{
  int old_rank1, new_rank1;
  int old_rank2, new_rank2;
  new_rank1 = i - 100;
  new_rank2 = i + k + 50;
  while (i > 100)
  {
    old_rank1 = new_rank1;
    i--;
    new_rank1 = i - 100;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 100));
  }

  i = i + k + 50;

  while (i >= 0)
  {
    old_rank2 = new_rank2;
    i--;
    new_rank2 = i;
    //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
    //@ assert(new_rank2 >= 0 || !(i >= 0));
  }
}