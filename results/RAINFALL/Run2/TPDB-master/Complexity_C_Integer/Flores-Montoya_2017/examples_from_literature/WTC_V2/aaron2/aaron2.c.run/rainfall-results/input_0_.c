#include <stdlib.h>

int nondet();

int aaron2(int tx,int x,int y) {

  if (tx>=0) {
    int old_rank1;
    int new_rank1 = x - y;
    while (x>=y) {
      old_rank1 = new_rank1;

      if (tx<0) return 0;
      if (nondet()>0) 
      {
        x=x-1-tx;
      }
      else
      {
        y=y+1+tx;
      }
      new_rank1 = x - y;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x>=y));
    }
  }
  return 0;
}


