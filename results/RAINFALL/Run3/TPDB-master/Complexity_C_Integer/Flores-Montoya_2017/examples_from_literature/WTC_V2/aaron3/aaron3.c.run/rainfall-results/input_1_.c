#include <stdlib.h>

int nondet();

int aaron3(int x,int y,int z,int tx) {
  int old_rank1, old_rank2;
  int new_rank1 = (z >= 0 ? z : 0) + (x - y);
  int new_rank2 = x - y;
  while (x>=y) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if (nondet()>0) {
      z = z - 1;
      tx = x;
      x = nondet();
      if (x > tx + z) return 0;
    } else {
      y = y + 1;
    }
    new_rank1 = (z >= 0 ? z : 0) + (x - y);
    new_rank2 = x - y;
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y));
  }
  return 0;
}

