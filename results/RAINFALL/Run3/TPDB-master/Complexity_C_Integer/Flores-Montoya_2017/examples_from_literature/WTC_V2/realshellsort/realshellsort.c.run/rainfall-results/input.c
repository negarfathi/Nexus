#include <stdlib.h>

int nondet();

void realshellsort(int array_size)//,int numbers[])
{
  int i, j, increment, temp;

  increment = array_size / 2;
  int old_rank1;
  int new_rank1 = increment;
  while (increment > 0)
  {
    old_rank1 = new_rank1;

    for (i=0; i < array_size; i++)
    {
      j = i;
      temp = nondet();//numbers[i];
      while ((j >= increment) && (nondet() > temp))
      {
        ;//numbers[j] = numbers[j - increment];
        j = j - increment;
      }
      ;//numbers[j] = temp;
    }

    increment = increment/2;
    new_rank1 = increment;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(increment > 0));
  }
}