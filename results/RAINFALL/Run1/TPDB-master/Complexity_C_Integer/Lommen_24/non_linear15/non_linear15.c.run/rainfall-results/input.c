#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int non_linear15(int x1, int x2) {
  int old_rank1, old_rank2;
  int new_rank1, new_rank2;
  if (x2 > 0) {
    new_rank1 = x1 / x2;
    new_rank2 = x1 % x2;
  } else {
    new_rank1 = 0;
    new_rank2 = 0;
  }
  while(x2 < x1 && x2 > 0) {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if(__VERIFIER_nondet_int()) {
      x1 = 2*x1;
      x2 = 3*x2;
    } else {
      x1 = 2*x1;
      x2 = 4*x2;
    }
    new_rank1 = (x2 > 0) ? x1 / x2 : 0;
    new_rank2 = (x2 > 0) ? x1 % x2 : 0;
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x2 < x1 && x2 > 0));
  }
  return 0;
}
