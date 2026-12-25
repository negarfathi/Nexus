#include <stdlib.h>

int speedFails4(int x,int n){
  int t;
  int b;
  if(b>=1) t=1; else  t=-1;

// >>> Infill Define <<<
  int old_rank1;
  int new_rank1 = n - x;
// >>> Infill Update Begin <<<

    {
      old_rank1 = new_rank1;
      if(b>=1)
	{
	  x=x+t;
	}
      else 
	{
	  x=x-t;
	}
      new_rank1 = n - x;
// >>> Infill Assert <<<
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(x <= n));
    }
  
  return 0;
}
