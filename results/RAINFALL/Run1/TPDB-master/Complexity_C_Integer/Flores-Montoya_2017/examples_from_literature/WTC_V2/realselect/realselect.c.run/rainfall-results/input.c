#include <stdlib.h>

int nondet();

void realselect(int array_size)//int numbers[])
{
  int i, j;
  int min, temp;

  int old_rank1, new_rank1 = array_size-1;
  for (i = 0; i < array_size-1; i++)
  {
    old_rank1 = new_rank1;
    min = i;
    for (j = i+1; j < array_size; j++)
    {
      if (nondet() < nondet())
        min = j;
    }
    ;
    //temp = numbers[i];
    //numbers[i] = numbers[min];
    //numbers[min] = temp;
    new_rank1 = array_size-1 - (i+1);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < array_size-1));
  }
}