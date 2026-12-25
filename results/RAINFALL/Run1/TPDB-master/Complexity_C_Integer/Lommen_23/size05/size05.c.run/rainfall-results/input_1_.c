#include <stdlib.h>

int size05(int a, int b, int c) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = a;
  int new_rank2 = (b == 0) ? 1 : 0;
  while(a > 0 && c != 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    a = a - b*b;
    b = b + c*c;
    new_rank1 = a;
    new_rank2 = (b == 0) ? 1 : 0;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(a > 0 && c != 0));
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}

