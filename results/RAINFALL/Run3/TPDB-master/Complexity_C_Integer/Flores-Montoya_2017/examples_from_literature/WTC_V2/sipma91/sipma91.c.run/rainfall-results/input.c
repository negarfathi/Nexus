#include <stdlib.h>

void sipma91(int x){
  int y1, y2, z;

  y1 = x;
  y2 = 1;

  if(y1 > 100) z = y1 - 10;
  else {
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 100 - y1;
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    while(y1 <= 100){
      old_rank1 = new_rank1;
      y1 = y1 + 11;
      y2 = y2 + 1;
      new_rank1 = 100 - y1;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(y1 <= 100));
    }

    while(y2 > 1){
      y1 = y1 - 10;
      y2 = y2 - 1;
      if(y1 > 100 && y2 == 1) z = y1 - 10;
      else {
        if(y1 > 100){
          y1 = y1 - 10;
          y2 = y2 - 1;
        }
        y1 = y1 + 11;
        y2 = y2 + 1;
      }
    }
  }
}