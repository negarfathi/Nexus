#include <stdlib.h>

int nondet();

void speed_popl10_sequential_single(int n)
{
  int x=0;

  while (x<n) {
    if (nondet()>0) break;
    x=x+1;
  }
  int old_rank1;
  int new_rank1 = (x < n) ? (n - x) : 0;
  while (x<n)
  {
    old_rank1 = new_rank1;
    x=x+1;
    new_rank1 = (x < n) ? (n - x) : 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
  }
}