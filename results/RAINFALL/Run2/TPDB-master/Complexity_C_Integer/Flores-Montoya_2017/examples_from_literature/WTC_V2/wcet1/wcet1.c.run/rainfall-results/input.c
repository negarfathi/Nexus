#include <stdlib.h>

int nondet();

int wcet1 (int n) {
  int i,j;

  j=0;
  i=n;
  if (n>=1) 
// >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = j;
    do {
      if (nondet()>0){
          j++;
          if(j>=n) j=0;
        }
      else {
        j--;
        if(j<=0) j=0;
      }
      
      i--;
// >>> Infill Update End <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      new_rank1 = i;
      new_rank2 = j;
// >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 0));
    }
    while(i>0);
// >>> Infill Update Begin <<<
    ;
  return 0;
}
