#include <stdlib.h>

int size05(int a, int b, int c) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = a;
  while(a > 0 && c != 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = a - b*b;
    b = b + c*c;
    new_rank1 = a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0 && c != 0));
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}


