#include <stdlib.h>


int nondet();


void t62(int l, int h) {
  if (l>= h) return;
  for (;;) {
// >>> Infill Update End <<<
// >>> Infill Assert <<<
// >>> Infill Define <<<
    do { l++; } while (l<h && nondet()>0);
// >>> Infill Update Begin <<<

    do { h--; } while (l<h && nondet()>0);
    if (l >= h) break;
  }
}

