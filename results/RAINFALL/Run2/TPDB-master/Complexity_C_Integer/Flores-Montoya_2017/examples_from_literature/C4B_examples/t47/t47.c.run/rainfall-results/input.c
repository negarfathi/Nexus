#include <stdlib.h>

void t47(int n)
{
  int flag = 1;

// >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = (n>0? n:0);
  int new_rank2 = flag;
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

// >>> Infill Update End <<<
    new_rank1 = (n>0? n:0);
    new_rank2 = flag;

// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(flag>0));
  }
}