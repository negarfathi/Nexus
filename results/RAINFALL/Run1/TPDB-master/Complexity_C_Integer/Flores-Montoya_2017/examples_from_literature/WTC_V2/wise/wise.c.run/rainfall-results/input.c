#include <stdlib.h>

void wise(int x,int y){
  if(x<0 || y<0) return;
  // >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = (x > y ? x - y : y - x) - 2;
  while(x-y>2 || y-x>2)
  // >>> Infill Update Begin <<<
  {
    old_rank1 = new_rank1;
    if(x < y) ++x;
    else ++y;
    new_rank1 = (x > y ? x - y : y - x) - 2;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x - y > 2 || y - x > 2));
  }
  // >>> Infill Update End <<<
}