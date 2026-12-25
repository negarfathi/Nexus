#include <stdlib.h>

int nondet();

int wcet0 (int n) {
  int i,j;

  j=0;
  i=n;
  if (n>=1) 
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i;
    do {
      if (nondet()>0){
          j++;
          if(j>=n) j=0;
        }
      else {
        j--;
        if(j<=-n) j=0;
      }
      
      i--;
// >>> Infill Update End <<<
      new_rank1 = i;
// >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(i > 0));
    }
    while(i>0);
// >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
  return 0;
}
