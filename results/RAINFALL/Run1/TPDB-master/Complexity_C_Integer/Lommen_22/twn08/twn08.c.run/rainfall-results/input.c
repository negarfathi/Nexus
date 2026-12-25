#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

void f(int x, int y, int f, int a, int b, int c) {
  int u = __VERIFIER_nondet_int();
  int v = __VERIFIER_nondet_int();

  x = u;
  f = v;
  while (1) {
    if (1<=x && x<=3 && f == 0) {
      x = x+1;
      v = __VERIFIER_nondet_int();
      f = v;
    } else if (y>1 && f == 1) {
      y = y-1;
      v = __VERIFIER_nondet_int();
      f = v;
    } else {
      // >>> Infill Define <<<
      int old_rank1;
      int new_rank1 = b*b - a;
      while(a < b*b && a > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        a = 5*a + c*c;
        b = 2*b;
        new_rank1 = b*b - a;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a < b*b && a > 0));
      }
      break;
    }
  }
}