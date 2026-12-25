#include <stdlib.h>

void speed_popl10_simple_single_2(int n, int m)
{
  int x=0;
  int y=0;
  int old_rank1, old_rank2;
  int new_rank1 = (x < n) ? (n - x) : 0;
  int new_rank2 = (y < m) ? (m - y) : 0;

  for (;;) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    if (x<n) {
      x=x+1; y=y+1;
    }
    else if (y<m) {
      x=x+1; y=y+1;
    }
    else
      break;

    new_rank1 = (x < n) ? (n - x) : 0;
    new_rank2 = (y < m) ? (m - y) : 0;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < n || y < m));
  }
}