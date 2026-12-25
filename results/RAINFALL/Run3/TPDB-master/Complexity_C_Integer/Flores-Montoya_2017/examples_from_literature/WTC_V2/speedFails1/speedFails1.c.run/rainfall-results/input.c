#include <stdlib.h>

int speedFails1(int i,int n,int m){
  
// >>> Infill Update End <<<
int old_rank1, new_rank1;
new_rank1 = n - i;
// >>> Infill Assert <<<
 //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
 //@ assert(new_rank1 >= 0 || !(i <= n));
// >>> Infill Define <<<
  while(i<=n) {i=i+m;};
// >>> Infill Update Begin <<<
old_rank1 = new_rank1;
  
  return 0;
}