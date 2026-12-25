#include <stdlib.h>

int nondet();

void sipmabubble(int n){
  /* n >= 0 */
  //int A[100];
  int tmp;

  int i, j;

  i = n;
// >>> Infill Define <<<
  while(i >= 0){
// >>> Infill Update Begin <<<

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
// >>> Infill Update End <<<
// >>> Infill Assert <<<
  }
}
