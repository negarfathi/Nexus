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
  int old_rank1, old_rank2;
  int new_rank1, new_rank2;
  new_rank1 = c + (n <= 100 ? (100 - n) : 0);
  new_rank2 = 0;
  while (c > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if (n > 100) {
      n = n - 10;
      c = c - 1;
    } else {
      n = n + 11;
      c = c + 1;
    }
    // >>> Infill Update End <<<
    new_rank1 = c + (n <= 100 ? (100 - n) : 0);
    new_rank2 = 0;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert(new_rank1 >= 0 || !(c > 0));
    //@ assert(new_rank2 >= 0 || !(c > 0));
  }
  return 0;
}
