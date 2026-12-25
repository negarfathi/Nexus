#include <stdlib.h>

int nondet();

int rsd (int r)
{

  int da,db,temp;
  int c1;
  c1=0;
  if (r>=0){
    da = 2*r;
    db = 2*r;
    int old_rank1, new_rank1;
    new_rank1 = da - r;
    while (da >=r) {
      old_rank1 = new_rank1;
      if (nondet()>0){
        da --;
      }
      else{
        temp = da;
        da = db - 1;
        db = temp;
      }
      c1++;
      new_rank1 = da - r;
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(da >= r));
    }
  }

  return 0;

}