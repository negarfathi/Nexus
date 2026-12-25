#include <stdlib.h>

int nondet();

void realbubble(int length)
{
  //int *array;
  int i, j, temp;
  int test; /*use this only if unsure whether the list is already sorted or not*/

  int old_rank1;
  int new_rank1 = length - 1;
  for(i = length - 1; i > 0; i--)
  {
    old_rank1 = new_rank1;
    test=0;
    for(j = 0; j < i; j++)
    {
      if(nondet() > nondet()) /* compare neighboring elements */
      {
        temp = nondet();    /* swap array[j] and array[j+1] */
        ;//array[j] = array[j+1];
        ;//array[j+1] = temp;
        test=1;
      }
    } /*end for j*/
    if(test==0) break; /*will exit if the list is sorted!*/
    new_rank1 = i - 1;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
  } /*end for i*/
      
}/*end bubbleSort*/