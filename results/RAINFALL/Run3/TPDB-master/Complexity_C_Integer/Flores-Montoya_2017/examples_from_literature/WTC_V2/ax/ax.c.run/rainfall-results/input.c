#include <stdlib.h>

int ax(int i,int j,int n) {
 
    i=0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = n-1 - i;
    new_rank2 = j - (n-1);
    do {
      j=0;
      while(j<n-1) ++j;
    // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
    // >>> Infill Update End <<<
      ++i;
      new_rank1 = n-1 - i;
      new_rank2 = j - (n-1);
    // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(j>=n-1 && i<n-1));
    }
    while(j>=n-1 && i<n-1);

  return 0;
}
