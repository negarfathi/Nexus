#include <stdlib.h>

void peed_pldi09_fig4_2(int n, int m)
{
  int va=n;
  int vb=0;

  /* assert(n > 0); */
  if(m <= 0) return;

  int old_rank1, old_rank2;
  int new_rank1 = va;
  int new_rank2 = vb;

  while (va > 0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (vb < m) { 
      vb=vb+1; 
      va=va-1;
    } else {
      vb=vb-1;
      vb=0;
    }

    new_rank1 = va;
    new_rank2 = vb;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(va > 0));
  }
}


