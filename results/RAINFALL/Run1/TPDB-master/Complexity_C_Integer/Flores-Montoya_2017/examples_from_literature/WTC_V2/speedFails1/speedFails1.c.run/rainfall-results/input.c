#include <stdlib.h>

int speedFails1(int i,int n,int m){
  
// >>> Infill Define <<<
  if (m <= 0) return 0;
  int old_rank1;
  int new_rank1 = n - i;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
// >>> Infill Update Begin <<<

  while(i<=n) {
    old_rank1 = new_rank1;
    i = i + m;
    new_rank1 = n - i;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i <= n));
  };
  
  return 0;
}
