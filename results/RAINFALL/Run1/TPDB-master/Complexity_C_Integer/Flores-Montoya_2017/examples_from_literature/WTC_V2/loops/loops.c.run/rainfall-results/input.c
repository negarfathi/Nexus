#include <stdlib.h>



void loops(int n){
  /* n > 0 */
  int x, y;
  
  x = n;
  if(x >= 0)
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x;
  int new_rank2 = 0;
  while(x >= 0){
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  
      y = 1;
      if(y < x)
        while(y < x)
          y = 2*y;
      x = x - 1;
  // >>> Infill Update End <<<
  new_rank1 = x;
  new_rank2 = y;
  // >>> Infill Assert <<<
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
  }

}


