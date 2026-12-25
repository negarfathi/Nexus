#include <stdlib.h>

void t20(int x, int y)
{
  while (x < y)
    x++;
// >>> Infill Define <<<
int old_rank1, new_rank1;
new_rank1 = x - y;
  while (y < x)
// >>> Infill Update Begin <<<
{
    old_rank1 = new_rank1;
// >>> Infill Update End <<<
    y++;
    new_rank1 = x - y;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(y < x));
}
}