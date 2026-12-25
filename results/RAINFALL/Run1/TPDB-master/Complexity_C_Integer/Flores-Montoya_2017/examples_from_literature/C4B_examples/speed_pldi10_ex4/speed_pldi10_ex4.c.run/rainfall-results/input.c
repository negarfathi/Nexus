#include <stdlib.h>

void speed_pldi10_ex4(int n)
{
  int flag=1;

// >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = flag + (n>0);
// >>> Infill Update Begin <<<

  while (flag>0) {
    old_rank1 = new_rank1;

    flag=0;
    while (n>0) {
      n=n-1;       
      flag=1;
    }
// >>> Infill Update End <<<
    new_rank1 = flag + (n>0);
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(flag>0));
  }
}
