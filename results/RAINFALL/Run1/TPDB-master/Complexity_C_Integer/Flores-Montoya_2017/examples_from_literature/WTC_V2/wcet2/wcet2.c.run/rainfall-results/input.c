#include <stdlib.h>

int wcet2 (int i) {
  int j;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = 5 - i;
  while(i<5){
// >>> Infill Update Begin <<<

    old_rank1 = new_rank1;

    j=0;
    while(i>2 && j<=9) j++;
    i++;
    new_rank1 = 5 - i;

// >>> Infill Update End <<<
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < 5));
  }

  return 0;
}