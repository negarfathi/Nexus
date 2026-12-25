#include <stdlib.h>

int catmouse(int m,int n){

  int x;
  x=0;
  
// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - x;
// >>> Infill Update Begin <<<
    {
      old_rank1 = new_rank1;
      if (x<=m) ++x;
      else --x;
// >>> Infill Update End <<<
      new_rank1 = n - x;
// >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x <= n));
    }
  
  return 0;
}
