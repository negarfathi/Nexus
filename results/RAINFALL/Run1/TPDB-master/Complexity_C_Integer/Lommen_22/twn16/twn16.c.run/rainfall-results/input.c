#include <stdlib.h>

int twn16(int y) {
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = 42 - y;
  while(y <= 42 && y > 0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    y = 2*y;
    new_rank1 = 42 - y;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y <= 42 && y > 0));
  }
  return 0;
}


