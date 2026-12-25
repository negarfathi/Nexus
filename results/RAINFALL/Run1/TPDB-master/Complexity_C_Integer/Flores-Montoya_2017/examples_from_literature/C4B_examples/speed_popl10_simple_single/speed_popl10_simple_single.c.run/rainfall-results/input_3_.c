#include <stdlib.h>

int nondet();

void speed_popl10_simple_single(int n)
{
  int x=0;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - x;
  while (x<n) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    if (nondet()>0)
      x=x+1;
    else 
      x=x+1;
    new_rank1 = n - x;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
}

