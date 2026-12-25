#include <stdlib.h>

int nondet();

int terminatorbubble(int size) {
  int error;
  int b;
  int j;
  int t;
  error=0;
  b=size;
  if (size>0) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = b;
  while (b>=1) {
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;

    if (size<=0) return 0;
    j=1;
    t=0;
    while (j<=b-1) {
      if (j<1 || j>size) { return 0; }
      if (j+1<1 || j+1>size) { return 0; }
      if (nondet()>0){ t=j;}
      j=j+1;
    }
    if (1>t || t>=b) return 0;
    b=t;
  // >>> Infill Update End <<<
  new_rank1 = b;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(b>=1));
  }
  }
  return 0;
}
