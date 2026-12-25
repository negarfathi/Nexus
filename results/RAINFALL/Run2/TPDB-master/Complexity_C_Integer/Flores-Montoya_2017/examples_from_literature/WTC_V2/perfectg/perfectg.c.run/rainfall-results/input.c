#include <stdlib.h>

int perfectg(int x){
  int y1, y2, y3;

  if(x <= 1) goto D;

  y1=x;
  y2=x;
// >>> Infill Define <<<
  int old_rank1, new_rank1, old_rank2, new_rank2;
  new_rank1 = y1;
  new_rank2 = y2;
  y3=x;

 A:
 // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
  y1 = y1-1;
  if(y1 == 0) goto D;
 B:
  if(y2 < y1) goto F;
  y2 = y2-y1;
  goto B;
 F:
  if(y2 != 0) goto C;
  y3 = y3 - y1;
 C:
  y2 = x;
 // >>> Infill Update End <<<
  new_rank1 = y1;
  new_rank2 = y2;
 // >>> Infill Assert <<<
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y1 > 0));
  goto A;
 D:return (y3 == 0);
}