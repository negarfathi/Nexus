#include <stdlib.h>

int nondet();

void speed_pldi10_ex1(int n)
{
  int i;
  int j;

  i=0;
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - i;
  int new_rank2 = n;
  while (i<n) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    j=i+1;
    while (j<n) {
      if (nondet()>0) {
        j=j-1;
        n=n-1;
      }
      j=j+1;
    }
    i=i+1;
    // >>> Infill Update End <<<
    new_rank1 = n - i;
    new_rank2 = n;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < n));
  }
}