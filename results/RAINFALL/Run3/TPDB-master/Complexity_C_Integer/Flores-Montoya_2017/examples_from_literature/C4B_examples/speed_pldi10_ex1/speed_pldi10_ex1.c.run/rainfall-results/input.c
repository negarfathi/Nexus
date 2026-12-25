#include <stdlib.h>

int nondet();

void speed_pldi10_ex1(int n)
{
  int i;
  int j;

  i=0;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - i;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;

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
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(i < n));
}
