#include <stdlib.h>

void t27(int n, int y)
{
  int old_rank1;
  int new_rank1 = -n;
  while (n<0) {
    old_rank1 = new_rank1;
    n++;
    y+=1000;
    while (y>=100)
      y-=100;
    new_rank1 = -n;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(n<0));
  }
}