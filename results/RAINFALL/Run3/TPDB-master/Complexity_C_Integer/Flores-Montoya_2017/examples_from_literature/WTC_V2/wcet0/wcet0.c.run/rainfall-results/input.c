#include <stdlib.h>

int nondet();

int wcet0 (int n) {
  int i,j;

  j=0;
  i=n;
  if (n>=1) 
    { int old_rank1;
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
        old_rank1 = new_rank1;
        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i>0));
      }
      while(i>0);
    }
  return 0;
}
