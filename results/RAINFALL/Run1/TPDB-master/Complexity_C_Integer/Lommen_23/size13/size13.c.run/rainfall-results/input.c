#include <stdlib.h>

int size13(int a, int b, int c, int d) {
  int t1 = a;
  int t2 = 0;
  int t3 = 0;
  while(t1 > 0) {
    t1 = t1 - 1;
    t2 = b + c;
    t3 = t3 + t1*t1;
    while(t2 > 0) {
      t2 = t2 - 1;
      c = a;
      b = d;
    }
    d = b;
  }
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = t3;
  while(t3 > 0) {
  // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
  // >>> Infill Update End <<<
    t3 = t3 - 1;
    new_rank1 = t3;
  // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(t3 > 0));
  }
  return 0;
}