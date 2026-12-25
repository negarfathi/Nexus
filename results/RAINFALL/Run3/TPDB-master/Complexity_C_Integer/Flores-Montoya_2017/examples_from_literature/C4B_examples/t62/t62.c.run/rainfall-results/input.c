#include <stdlib.h>


int nondet();


void t62(int l, int h) {
  if (l>= h) return;
  for (;;) {
    do { l++; } while (l<h && nondet()>0);
// >>> Infill Update End <<<
// >>> Infill Assert <<<
// >>> Infill Define <<<
    do { h--; } while (l<h && nondet()>0);
// >>> Infill Update Begin <<<

    if (l >= h) break;
  }
}

