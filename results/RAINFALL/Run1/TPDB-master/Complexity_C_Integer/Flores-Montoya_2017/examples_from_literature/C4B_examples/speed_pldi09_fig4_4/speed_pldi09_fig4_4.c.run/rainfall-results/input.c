#include <stdlib.h>

void peed_pldi09_fig4_4(int n, int m)
{
  int i=n;

  if(0 >= m) return;

  int old_rank1;
  int new_rank1 = i;

  while (i > 0) {
    old_rank1 = new_rank1;

    if (i < m)
      i=i-1;
    else
      i=i-m;
    new_rank1 = i;

    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
  }
}

