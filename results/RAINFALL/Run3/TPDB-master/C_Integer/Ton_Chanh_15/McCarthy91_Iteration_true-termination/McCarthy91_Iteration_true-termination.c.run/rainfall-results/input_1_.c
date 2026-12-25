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
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = 12 * c + ((n <= 100) ? (100 - n) : (n - 100));
  while (c > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    if (n > 100) {
      n = n - 10;
      c = c - 1;
    } else {
      n = n + 11;
      c = c + 1;
    }
    new_rank1 = 12 * c + ((n <= 100) ? (100 - n) : (n - 100));
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(c > 0));
  }
  return 0;
}


