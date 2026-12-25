#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int size11(int a, int b, int c, int d, int e) {
  while(e > 0) {
    e = e - 1;
    int u = __VERIFIER_nondet_int();
    if(u > 0) {
      c = a + b;
      d = b;
    } else {
      c = b;
      d = a + b;
    }
    a = c + d;
  }
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = a;
  while(a > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = a - 1;
    new_rank1 = a;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0));
  }
  return 0;
}
