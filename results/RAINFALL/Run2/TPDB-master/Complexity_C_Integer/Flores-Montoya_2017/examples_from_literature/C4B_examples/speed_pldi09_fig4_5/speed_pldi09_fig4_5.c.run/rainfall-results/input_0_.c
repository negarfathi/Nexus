#include <stdlib.h>

void peed_pldi09_fig4_5(int n, int m, int dir)
{
  int i;

  if (0 >= m) return;
  if (m >= n) return;

  i = m;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (dir == 1) ? (n - i) : i;
  while (0 < i && i < n) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// body
    if (dir == 1)
      i++;
    else
      i--;

// >>> Infill Update End <<<
    new_rank1 = (dir == 1) ? (n - i) : i;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(0 < i && i < n));
  }
}

