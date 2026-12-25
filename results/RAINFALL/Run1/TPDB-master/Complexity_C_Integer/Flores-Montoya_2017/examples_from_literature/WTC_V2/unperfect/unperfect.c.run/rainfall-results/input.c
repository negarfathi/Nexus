#include <stdlib.h>

int unperfect(int x){
  int y1, y2, y3;

  if(x <= 0) return 0;

  y1=y2=y3=x;

  int old_rank1, old_rank2;
  int new_rank1 = y1;
  int new_rank2 = y2;

  for(;;){
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

    y1 = y1-1;
    if(y1 == 0) break;
    while(y2 >= y1) y2 = y2 - y1;
    if(y2 == 0)
      y3 = y3 - y1;
    y2 = x;

    new_rank1 = y1;
    new_rank2 = y2;

    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(y1 > 0));
  }

  return (y3 == 0);
}