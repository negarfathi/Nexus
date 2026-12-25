#include <stdlib.h>

int nondet();

void real2(int len)
{
  //int tab[10];
  int   tmp;
  int   again;
  int   i;

  // >>> Infill Define <<<
  int old_rank1, old_rank2;
  int new_rank1, new_rank2;
  new_rank1 = (len > 0) ? len : 0;
  new_rank2 = 1;
  // >>> Infill Update Begin <<<

  for (again = 1; again;)
  // >>> Infill Update End <<<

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
      // >>> Infill Update Begin <<<
      old_rank1 = new_rank1;
      old_rank2 = new_rank2;
      new_rank1 = len - i;
      new_rank2 = again;
      // >>> Infill Update End <<<
      // >>> Infill Assert <<<
      //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
      //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < (len - 1)));
    }
  }
}
