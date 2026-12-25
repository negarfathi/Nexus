#include <stdlib.h>

int nondet();

void realheapsort_step1(int N)
{
  int temp;
  int k,j,m;
  if(N > 2){
    int old_rank1;
    int new_rank1 = N-2;
    for (k=1;k<=N-1;k++)
    {
      old_rank1 = new_rank1;
      new_rank1 = N-1 - k;
      j=k;
      while ((j>0) && (nondet()>nondet()))
      {
        temp = nondet();
        j = (j+1)/2-1;
      }
      //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
      //@ assert(new_rank1 >= 0 || !(k <= N-1));
    }
  }
}