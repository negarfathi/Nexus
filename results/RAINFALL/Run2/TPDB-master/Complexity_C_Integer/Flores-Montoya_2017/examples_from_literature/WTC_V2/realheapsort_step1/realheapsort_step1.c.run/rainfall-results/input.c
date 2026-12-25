#include <stdlib.h>


int nondet();

//realheapsort - contruction only
// avec aspic -delay 5
void realheapsort_step1(int N)
{
  //int t[100],
  int temp;
  int k,j,m;
  if(N > 2){
  //construction
// >>> Infill Define <<<
  int old_rank1, new_rank1 = N - 1;
// >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
// >>> Infill Update End <<<
  for (k=1;k<=N-1;k++)
// >>> Infill Update Begin <<<
  {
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
// >>> Infill Update End <<<
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(k <= N-1));
  }
  }
}