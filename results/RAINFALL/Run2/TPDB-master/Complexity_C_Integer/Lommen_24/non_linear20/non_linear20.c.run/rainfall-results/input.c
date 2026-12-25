#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int non_linear20(int x1, int x2) {
  int t = __VERIFIER_nondet_int();
  int old_rank1, old_rank2, new_rank1, new_rank2;
  new_rank1 = x1 - x2;
  new_rank2 = (x2 > 0) ? x1 / x2 : 0;
  while(x2 < x1 && x2 > 0 && t >= 3) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    x1 = 2*x1;
    x2 = t*x2;
    int t = __VERIFIER_nondet_int();
    new_rank1 = x1 - x2;
    new_rank2 = x1 / x2;
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x2 < x1 && x2 > 0 && t >= 3));
  }
  return 0;
}
