#include <stdlib.h>

int nondet();

void sipmabubble(int n){
  /* n >= 0 */
  //int A[100];
  int tmp;

  int i, j;

  i = n;
  int old_rank1, new_rank1 = i;
  while(i >= 0){
    old_rank1 = new_rank1;

    j = 0;
    while(j <= i-1){
      if(nondet() > nondet()){
	  ;
	  //tmp = A[j];
      //A[j] = A[j+1];
      //A[j+1] = tmp;
	}
      ++j;
    }
    i--;
    new_rank1 = i;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i >= 0));
  }
}