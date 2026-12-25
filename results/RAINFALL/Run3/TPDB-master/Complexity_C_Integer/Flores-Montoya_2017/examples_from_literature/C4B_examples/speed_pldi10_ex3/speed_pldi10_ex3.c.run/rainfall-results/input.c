#include <stdlib.h>

int nondet();

void speed_pldi10_ex3(int n)
{
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n;
  while (n>0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    n=n-1;
    while (n>0) {
      if (nondet()>0) break;
      n=n-1;
    }
    new_rank1 = n;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(n>0));
  }
}