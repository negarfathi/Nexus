#include <stdlib.h>

int twn15(int a, int b, int c, int d, int e) {
  while(a > 0) {
    b = a;
    c = e;
    if(-5 <= d && d <= 5) {
      // >>> Infill Define <<<
      int old_rank1, old_rank2;
      int new_rank1, new_rank2;
      new_rank1 = c - b*b - d*d*d*d*d;
      new_rank2 = b*b;
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      // >>> Infill Update End <<<
      b = -2*b;
      c = 3*c - d*d*d;
      new_rank1 = c - b*b - d*d*d*d*d;
      new_rank2 = b*b;
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(b != 0 && b*b + d*d*d*d*d < c));
    }
    else if (d > 0) {
      // >>> Infill Define <<<
      int old_rank1, old_rank2;
      int new_rank1, new_rank2;
      new_rank1 = c - b*b - d*d*d*d*d;
      new_rank2 = b*b;
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      // >>> Infill Update End <<<
      b = -2*b;
      c = 3*c - d*d*d;
      new_rank1 = c - b*b - d*d*d*d*d;
      new_rank2 = b*b;
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(b != 0 && b*b + d*d*d*d*d < c));
    }
    a = a - 1;
  }
  return 0;
}
