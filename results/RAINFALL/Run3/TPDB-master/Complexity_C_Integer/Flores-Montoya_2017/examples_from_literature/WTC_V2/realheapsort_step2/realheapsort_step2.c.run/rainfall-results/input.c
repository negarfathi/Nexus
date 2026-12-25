#include <stdlib.h>

int nondet();

void realheapsort_step2(int N)
{
  int temp;
  int k,j,m;
  if(N > 2){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = N-2;
    int new_rank2 = N-2;
    // >>> Infill Update Begin <<<
    for (k=0;k<=N-2;k++)
    {
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      j = 0; m=0;
      temp =nondet();// t[N-k-1];
      ;//t[N-k-1]=t[0];
      ;//t[0]=temp;
      while(2*j+1<=N-2-k)
      {
        if ((2*j+1==N-2-k) || (nondet()<nondet()))
          m=2*j+1;
        else
          m=2*j+2;
        if (nondet()>nondet())
        {
          temp=nondet();//t[m];
          ;//t[m]=t[j];
          ;//t[j]=temp;
          j=m;
        }
        else j=N;
      }
      // >>> Infill Update End <<<
      new_rank1 = N-2-k;
      new_rank2 = N-2-k - 2*j;
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0) || !(k <= N-2));
      //@ assert((new_rank2 >= 0) || !(2*j+1 <= N-2-k));
    }
  }
}