#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int size11(int a, int b, int c, int d, int e) {
  int old_rank1;
  int new_rank1 = e;
  while(e > 0) {
    old_rank1 = new_rank1;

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
    new_rank1 = e;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(e > 0));
  }
  while(a > 0) {
    a = a - 1;
  }
  return 0;
}


