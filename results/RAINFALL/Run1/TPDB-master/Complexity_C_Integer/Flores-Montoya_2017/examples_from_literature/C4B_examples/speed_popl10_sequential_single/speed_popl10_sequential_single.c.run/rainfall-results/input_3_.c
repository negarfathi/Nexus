#include <stdlib.h>

int nondet();

void speed_popl10_sequential_single(int n)
{
  int x=0;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - x;
  while (x<n) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    if (nondet()>0) break;
    x=x+1;
    new_rank1 = n - x;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
  while (x<n)
    x=x+1;
}

