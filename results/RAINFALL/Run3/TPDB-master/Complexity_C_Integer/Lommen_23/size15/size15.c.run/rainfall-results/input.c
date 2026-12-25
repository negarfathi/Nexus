#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

void size15(int x, int y, int f, int a, int b, int c) {
  int u = __VERIFIER_nondet_int();
  int v = __VERIFIER_nondet_int();

  x = u;
  f = v;
  while (1) {
    if (1 <= x && x <= 3 && f == 0) {
      x = x + 1;
      v = __VERIFIER_nondet_int();
      f = v;
    } else if (y > 1 && f == 1) {
      y = y - 1;
      v = __VERIFIER_nondet_int();
      f = v;
    } else {
      while(a < b && c != 0) {
        a = a + c*c*c;
        b = b + c*c;
        c = c + 1;
      }
      break;
    }
  }
// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = b;
  while(b > 0) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
// >>> Infill Update End <<<
    b = b - 1;
    new_rank1 = b;
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(b > 0));
  }
}