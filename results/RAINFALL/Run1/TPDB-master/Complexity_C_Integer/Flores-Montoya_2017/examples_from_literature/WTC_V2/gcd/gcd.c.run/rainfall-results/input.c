#include <stdlib.h>

void gcd(int x, int y){
  if(x<=0) return;
  if(y<=0) return;
// >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = x;
  int new_rank2 = y;
  while(x != y)
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    if(x<y) y = y-x;
    else x = x-y;
// >>> Infill Update End <<<
    new_rank1 = x;
    new_rank2 = y;
// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x != y));
}
