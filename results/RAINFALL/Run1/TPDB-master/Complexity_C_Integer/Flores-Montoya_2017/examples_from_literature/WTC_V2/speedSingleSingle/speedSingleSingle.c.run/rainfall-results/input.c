#include <stdlib.h>

int nondet();

int speedSingleSingle(int n)
{
  int x;
  x=0;
  int old_rank1;
  int new_rank1 = (n - x > 0) ? (n - x) : 0;
  while (x<n)
  {
    old_rank1 = new_rank1;
    if (nondet()>0) x++ ; else x++;  
    new_rank1 = (n - x > 0) ? (n - x) : 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
  return 0;
}


