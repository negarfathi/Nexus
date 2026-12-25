#include <stdlib.h>

int nondet();

int nd_loop(){
  int x,y;

  x=0;
  int old_rank1;
  int new_rank1 = 10 - x;
  do {
    y=x;
    x=nondet();

    if ((x-y>2) || (x-y<1)) break;
    old_rank1 = new_rank1;
    new_rank1 = 10 - x;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x<10));
  }
  while(x<10);
  old_rank1 = new_rank1;
  return 0;
}