#include <stdlib.h>

void loops(int n){
  /* n > 0 */
  int x, y;
  
  x = n;
  if(x >= 0)
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = x;
    while(x >= 0){
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
      y = 1;
      if(y < x)
        while(y < x)
          y = 2*y;
      x = x - 1;
  // >>> Infill Update End <<<
  new_rank1 = x;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(x >= 0));
    }

}