#include <stdlib.h>

int nondet();

int speedNestedMultiple(int x,int n,int y,int m)
{

// >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = n - x;
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    while (y<m && nondet()>0) y++ ; 
    x++;
// >>> Infill Update End <<<
    new_rank1 = n - x;
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x < n));
};
  return 0;
}
