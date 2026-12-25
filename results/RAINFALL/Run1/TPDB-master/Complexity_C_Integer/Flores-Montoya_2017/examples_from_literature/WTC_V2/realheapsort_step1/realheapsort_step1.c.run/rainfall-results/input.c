#include <stdlib.h>

int nondet();

void realheapsort_step1(int N)
{
  //int t[100],
  int temp;
  int k,j,m;
  if(N > 2){
  //construction
  int old_rank1, old_rank2;
  int new_rank1 = N;
  int new_rank2 = 0;
    for (k=1;k<=N-1;k++)
    {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        j=k;
        // t[pere j] > t[j]
        while ((j>0) && (nondet()>nondet()))
          {
            //swap j avec pere j puis j<-pere j
            temp = nondet();//t[j];
            ;//t[j] = t[(j+1)/2-1];
            ;//t[(j+1)/2-1] = temp;
            j = (j+1)/2-1;
          }
        new_rank1 = N - k;
        new_rank2 = j;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(k <= N-1));
        //@ assert(new_rank2 >= 0 || !(k <= N-1));
    }
  }
}