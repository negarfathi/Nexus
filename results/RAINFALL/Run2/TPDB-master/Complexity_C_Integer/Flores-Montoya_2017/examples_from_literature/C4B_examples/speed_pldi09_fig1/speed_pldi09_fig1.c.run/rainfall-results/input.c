#include <stdlib.h>

void speed_pldi09_fig1(int n)
{
  int x=0;
  int y=0;

  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = n - x;
  int new_rank2 = y;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;

  if (x < n) {
    y=y+1;
    x=x+1;
  } else if (y > 0)
    y=y-1;
  else
    break;
  // >>> Infill Update End <<<
  new_rank1 = n - x;
  new_rank2 = y;
  // >>> Infill Assert <<<
  //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
  //@ assert((new_rank2 >= 0) || !(x < n || y > 0));
}