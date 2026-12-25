#include <stdlib.h>

int nondet();

int aaron3(int x,int y,int z,int tx) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = z;
  int new_rank2 = x - y;
  while (x>=y) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (nondet()>0) {
      z=z-1;
      tx=x;
      x=nondet();
      if (x>tx+z) return 0;
    } else {
      y=y+1;
    }
    new_rank1 = z;
    new_rank2 = x - y;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
    //@ assert((new_rank2 >= 0) || !(x >= y));
  }
  return 0;
}


