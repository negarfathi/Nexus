#include <stdlib.h>

int nondet();

int relation1(int x,int y){

  x=0;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = 1;
// >>> Infill Update End <<<
  do {
    x=nondet();
    y=x;

    if ((x-y>2) || (x-y<1)) break;
  // >>> Infill Update End <<<
    new_rank1 = 0;
  // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x<10));
  }
  while(x<10);
// >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  return 0;
}
