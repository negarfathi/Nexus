#include <stdlib.h>

void speedpldi4(int m, int n){
  int i;

  if(m <= 0) return;
  if(n <= m) return;
  i=n;
  int old_rank1;
  int new_rank1 = i;
  while(i>0)
  {
    old_rank1 = new_rank1;
    if(i<m)
      --i;
    else
      i -= m;
    new_rank1 = i;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i>0));
  }
}