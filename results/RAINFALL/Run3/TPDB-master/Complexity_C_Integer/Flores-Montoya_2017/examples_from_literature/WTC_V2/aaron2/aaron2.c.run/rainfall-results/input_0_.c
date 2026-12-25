#include <stdlib.h>

int nondet();

int aaron2(int tx,int x,int y) {

  if (tx>=0) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x - y;
    while (x>=y) {
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      // >>> Infill Update End <<<
      if (tx<0) return 0;
      if (nondet()>0) 
      {
        x=x-1-tx;
      }
      else
      {
        y=y+1+tx;
      }
      // >>> Infill Assert <<<
      new_rank1 = x - y;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x >= y));
    }
  }
  return 0;
}


