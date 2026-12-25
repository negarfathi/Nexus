#include <stdlib.h>

int nondet();

int speedFails3(int x,int n,int t){
  int b=nondet();

  //@ assert(t > 0);
  int old_rank1;
  int new_rank1 = (b>0? n - x : x);

  while(x>=0 && x<=n)
  {
      old_rank1 = new_rank1;

      if(b>0)
      {
          x=x+t;
      }
      else
      {
          x=x-t;
      }

      new_rank1 = (b>0? n - x : x);

      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x>=0 && x<=n));
  }
  
  return 0;
}

