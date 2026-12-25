#include <stdlib.h>

int nondet();

void sipmabubble(int n){
  /* n >= 0 */
  //int A[100];
  int tmp;

  int i, j;

  i = n;
  while(i >= 0){
    j = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = i - j;
    new_rank2 = i;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if(nondet() > nondet()){
      ;
      //tmp = A[j];
      //A[j] = A[j+1];
      //A[j+1] = tmp;
    }
    ++j;
    // >>> Infill Update End <<<
    new_rank1 = i - j;
    new_rank2 = i;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(j <= i-1));
  }
  i--;
}