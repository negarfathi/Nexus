#include <stdlib.h>

int nondet();

void t62(int l, int h) {
  if (l>= h) return;
  // >>> Infill Define <<<
  int old_rank1, new_rank1 = h - l;
  for (;;) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // body
    do { l++; } while (l<h && nondet()>0);
    do { h--; } while (l<h && nondet()>0);
    if (l >= h) break;
    // >>> Infill Update End <<<
    new_rank1 = h - l;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(l < h));
  }
}