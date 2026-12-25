#include <stdlib.h>

int nondet();

void real2(int len)
{
  //int tab[10];
  int   tmp;
  int   again;
  int   i;

  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = len - 1;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // >>> Infill Update End <<<
  for (again = 1; again;)
  {
    for (again = 0, i = 0; i < (len - 1); i++)
    {
      if (nondet() > nondet())
      {
        tmp = nondet();//tab[i];
        ;//tab[i] = tab[i + 1];
        ;//tab[i + 1] = tmp;
        again = 1;
      }
    }
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(again));
  }
}