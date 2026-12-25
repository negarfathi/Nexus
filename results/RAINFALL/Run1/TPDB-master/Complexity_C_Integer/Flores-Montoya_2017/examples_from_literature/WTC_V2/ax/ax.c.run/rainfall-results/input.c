#include <stdlib.h>


int ax(int i,int j,int n) {
 
    i=0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n-1 - i;
    do {
      j=0;
      while(j<n-1) ++j;
    // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
    // >>> Infill Update End <<<
      ++i;
      new_rank1 = n-1 - i;
    // >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(j>=n-1 && i<n-1));
    }
    while(j>=n-1 && i<n-1);

  return 0;
}