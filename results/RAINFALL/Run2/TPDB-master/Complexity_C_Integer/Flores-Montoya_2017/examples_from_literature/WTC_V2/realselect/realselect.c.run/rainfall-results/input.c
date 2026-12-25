#include <stdlib.h>


int nondet();

void realselect(int array_size)//int numbers[])
{
  int i, j;
  int min, temp;

// >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1 = array_size - 1;
  int new_rank2 = 0;
// >>> Infill Update Begin <<<

  for (i = 0; i < array_size-1; i++)
  {
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;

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

// >>> Infill Update End <<<
    new_rank1 = array_size - 1 - (i + 1);
    new_rank2 = 0;

// >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < array_size-1));
  }
}