#include <stdlib.h>

int nondet();

int relation1(int x,int y){

  x=0;

  int old_rank1, new_rank1;
  new_rank1 = 1;
  old_rank1 = new_rank1;
  do {
    x=nondet();
    y=x;

    if ((x-y>2) || (x-y<1)) break;
    new_rank1 = 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x<10));
  }
  while(x<10);
  old_rank1 = new_rank1;
  return 0;
}
