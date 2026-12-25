#include <stdlib.h>

void speed_pldi10_ex4(int n)
{
  int flag=1;

  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n;
  int new_rank2 = flag;
  // >>> Infill Define <<<
  while (flag>0) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update Begin <<<
    flag=0;
    while (n>0) {
      n=n-1;       
      flag=1;
    }
    // >>> Infill Update End <<<
    new_rank1 = n;
    new_rank2 = flag;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(flag > 0));
  }
}