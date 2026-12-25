#include <stdlib.h>

int nondet();

void realshellsort(int array_size)
{
  int i, j, increment, temp;

  increment = array_size / 2;
  // >>> Infill Define <<<
  int old_rank1, new_rank1 = increment;
  // >>> Infill Update Begin <<<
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
    // >>> Infill Update End <<<
    new_rank1 = increment;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(increment > 0));
  }
}