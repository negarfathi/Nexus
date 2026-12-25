#include <stdlib.h>

int nondet();

int speedFails3(int x,int n,int t){
  int b=nondet();

  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = (b>0) ? (n - x) : (x);
  while(x>=0 && x<=n)
  // >>> Infill Update Begin <<<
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
  // >>> Infill Update End <<<
      new_rank1 = (b>0) ? (n - x) : (x);
  // >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && new_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x>=0 && x<=n));
  }
  return 0;
}
