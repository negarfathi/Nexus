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
    int old_rank1;
    int new_rank1 = b;
    while (b>=1) {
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
      new_rank1 = b;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(b>=1));
    }
  }
  return 0;
}