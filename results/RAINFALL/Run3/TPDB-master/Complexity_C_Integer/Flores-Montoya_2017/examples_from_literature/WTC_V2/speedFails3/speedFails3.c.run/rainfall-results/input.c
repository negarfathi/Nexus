#include <stdlib.h>

int nondet();

int speedFails3(int x,int n,int t){
  int b = nondet();
  int b_const = b; // b is constant during the loop

  //@ assert(t > 0);
  int old_rank1, old_rank2;
  int new_rank1 = (b_const>0? n - x : x);
  int new_rank2 = (b_const>0? 0 : 1);

  //@ assert(new_rank1 >= 0 && new_rank2 >= 0);

  while(x>=0 && x<=n)
  {
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;

      if(b_const>0)
      {
          x = x + t;
      }
      else
      {
          x = x - t;
      }

      new_rank1 = (b_const>0? n - x : x);
      new_rank2 = (b_const>0? 0 : 1);

      //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x>=0 && x<=n));
  }

  return 0;
}
