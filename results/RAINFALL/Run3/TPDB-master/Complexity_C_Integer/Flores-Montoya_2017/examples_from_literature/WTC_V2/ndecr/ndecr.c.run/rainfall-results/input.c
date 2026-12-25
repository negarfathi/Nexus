#include <stdlib.h>

/*ndecr == decr presque*/
int ndecr (int n)
{
  int i=n-1;

  // >>> Infill Define <<<
  int old_rank1, new_rank1 = i;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // >>> Infill Update End <<<
  new_rank1 = i;
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(i > 1));

  while(i>1) {
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    new_rank1 = i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 1));
    i--;
  }
  return 0;
}
