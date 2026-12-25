#include <stdlib.h>

void t47(int n)
{
  int flag = 1;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n;
  while (flag>0) {
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// body
    if (n>0) {
      n--;
      flag=1;
    } else
      flag=0;

// >>> Infill Update End <<<
    new_rank1 = n;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(flag > 0));
  }
}

