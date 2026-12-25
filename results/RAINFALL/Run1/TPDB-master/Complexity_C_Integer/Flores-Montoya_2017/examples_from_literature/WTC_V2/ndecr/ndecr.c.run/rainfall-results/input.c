#include <stdlib.h>

/*ndecr == decr presque*/
int ndecr (int n)
{
  int i=n-1;

  // >>> Infill Update End <<<
  // No update needed
  // >>> Infill Assert <<<
  //@ assert(1==1);
  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = i-1;
  old_rank1 = new_rank1 + 1;
  while(i>1) {i--;}
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  return 0;
}