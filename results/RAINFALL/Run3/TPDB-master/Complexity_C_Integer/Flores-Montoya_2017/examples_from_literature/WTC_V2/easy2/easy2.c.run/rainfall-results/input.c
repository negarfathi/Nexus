#include <stdlib.h>

int easy2(int z) {
  int x=12;
  int y=0;
  int old_rank1, new_rank1;
  new_rank1 = z;
  while (z>0) {
    old_rank1 = new_rank1;
    x=x+1;
    y=y-1;
    z=z-1;
    new_rank1 = z;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(z > 0));
  }
  return 0;
}
