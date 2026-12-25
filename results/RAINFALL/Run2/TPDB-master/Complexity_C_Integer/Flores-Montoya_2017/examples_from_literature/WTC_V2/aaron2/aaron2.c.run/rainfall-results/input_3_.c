#include <stdlib.h>

int nondet();

int aaron2(int tx,int x,int y) {

  if (tx>=0) {
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x - y;
    int new_rank2 = 0;
    while (x>=y) {
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      if (tx<0) return 0;
      if (nondet()>0) 
      {
        x=x-1-tx;
      }
      else
      {
        y=y+1+tx;
      }
      // >>> Infill Update End <<<
      new_rank1 = x - y;
      new_rank2 = 0;
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x>=y));
    }
  }
  return 0;
}


