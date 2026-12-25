#include <stdlib.h>

int perfect2(int x){
  int y1, y2, y3;

  if(x <= 0) return 0;

  y1=x;
  y2=x;
  y3=x;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = y1;
// >>> Infill Update Begin <<<
  old_rank1 = new_rank1;

// >>> Infill Update End <<<
  new_rank1 = y1;

// >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(1));
  }

  return (y3 == 0);
}
