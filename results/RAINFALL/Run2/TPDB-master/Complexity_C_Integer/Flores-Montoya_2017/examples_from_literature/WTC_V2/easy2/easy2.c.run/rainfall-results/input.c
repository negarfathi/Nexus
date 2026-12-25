#include <stdlib.h>

int easy2(int z) {
  int x=12;
  int y=0;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = z;
  while (z>0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x=x+1;
    y=y-1;
    z=z-1;
    new_rank1 = z;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(z>0));
  }
  return 0;
}


