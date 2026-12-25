#include <stdlib.h>

/*
 * Date: 07/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 */


extern int __VERIFIER_nondet_int(void);

int main() {
  int c, n;
  c = 1;
  n = __VERIFIER_nondet_int();
  int old_rank1, new_rank1 = c + ((n <= 100) ? (100 - n) : 0);
  while (c > 0) {
    old_rank1 = new_rank1;

    if (n > 100) {
      n = n - 10;
      c = c - 1;
    } else {
      n = n + 11;
      c = c + 1;
    }
    new_rank1 = c + ((n <= 100) ? (100 - n) : 0);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(c > 0));
  }
  return 0;
}
