#include <stdlib.h>

void speedpldi2(int n, int m){
  int v1, v2;
  if(n>=0 && m>0){

  V1N:  v1 = n;
  V2Z:  v2 = 0;
  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = v1;
  int new_rank2 = v2;
  WH:  while(v1 > 0)
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  old_rank2 = new_rank2;
    I:  if(v2<m){
      P:  ++v2;
      M:  --v1;
  // >>> Infill Update End <<<
  new_rank1 = v1;
  new_rank2 = v2;
  // >>> Infill Assert <<<
  //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
  //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(v1 > 0));
    } else 
      ZZ: v2 = 0;
  }
}