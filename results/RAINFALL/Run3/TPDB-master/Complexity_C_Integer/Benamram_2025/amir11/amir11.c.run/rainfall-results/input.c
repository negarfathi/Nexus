#include <stdlib.h>

/*
 * Example for complexity analysis
 * Contributed by Amir ben-Amram, june 2025
 */

int loop(int x1, int x2, int x3, int x4) {
  int old_rank1, old_rank2;
  int new_rank1 = (x1 > 0) ? x1 : 0;
  int new_rank2 = x2;
  while(x2 > 0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if (x1 > 0) {
      x1 = x1-2;
      x4++;
      x3 = x4;
      while (x3 > 0) {
        x2 += x3;
        x3-- ;
      }
    } else {
      x2-- ;
      x1 = -x1-2; 
    }
    new_rank1 = (x1 > 0) ? x1 : 0;
    new_rank2 = x2;
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x2 > 0));
  }
  return 0;
}
