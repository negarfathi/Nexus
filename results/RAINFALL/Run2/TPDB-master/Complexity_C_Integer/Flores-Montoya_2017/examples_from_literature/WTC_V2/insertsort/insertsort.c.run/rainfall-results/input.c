#include <stdlib.h>

int nondet();

void insertsort(int length)
{
  int i, j, value;

  // >>> Infill Define <<<
  int old_rank1, new_rank1;
  new_rank1 = length - 1;
  // >>> Infill Update Begin <<<
  old_rank1 = new_rank1;
  // body
  value = nondet();//a[i];
  for (j = i - 1; j >= 0 && nondet() > value; j--) {
    ;//a[j + 1] = a[j];
  }
  ;//a[j+1] = value;
  // >>> Infill Update End <<<
  new_rank1 = length - (i + 1);
  // >>> Infill Assert <<<
  //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
  //@ assert(new_rank1 >= 0 || !(i < length));
}