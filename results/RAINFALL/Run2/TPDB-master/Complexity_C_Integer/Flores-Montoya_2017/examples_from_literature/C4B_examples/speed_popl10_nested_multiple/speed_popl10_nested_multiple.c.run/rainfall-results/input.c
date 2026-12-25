#include <stdlib.h>

int nondet();

void speed_popl10_nested_multiple(int x, int n, int y, int m)
{
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = m - y;
  while (x<n) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (y<m) {
      if (nondet()>0)
        break;
      y=y+1;
    }
    x=x+1;
    // >>> Infill Update End <<<
    new_rank1 = n - x;
    new_rank2 = m - y;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n));
  }
}