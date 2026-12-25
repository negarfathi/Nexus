#include <stdlib.h>

int twn18(int a, int b, int c, int d, int e) {
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = a * (c + 2);
  int new_rank2 = b * b + c * c;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  // >>> Infill Update End <<<
  while(b*b > 1 && a*c + 2*a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    a = a;
    int b1 = b;
    int c1 = c;
    b = 3*b1 - 4*c1;
    c = 4*b1 - 3*c1;
    d = 5*d;
    e = 5*e - a*a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(b*b > 1 && a*c + 2*a > 0));
  }
  return 0;
}
