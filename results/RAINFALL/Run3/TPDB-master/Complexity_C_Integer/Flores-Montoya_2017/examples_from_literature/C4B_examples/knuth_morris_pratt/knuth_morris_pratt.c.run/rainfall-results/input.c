#include <stdlib.h>

/* Knuth-Morris-Pratt string searching */
int nondet();

int knuth_morris_pratt(int n, int m)
{
  int i = 0, j = 0, k = -1;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - i;
// >>> Infill Update Begin <<<

  while (i < n)
  {
    old_rank1 = new_rank1;
    while (j >= 0 && nondet()>0 ) {
       k = nondet();
       if (k <= 0) return 0;
       if (k >0) return 0;
       j -= k;
    }
    i++, j++;
    if (j == m)
        break;
// >>> Infill Update End <<<
    new_rank1 = n - i;
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < n));
  }
  return i;
}
