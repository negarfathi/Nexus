#include <stdlib.h>

int nondet();

void insertsort(int length)
{
  int i, j, value;

  int old_rank1, new_rank1;
  new_rank1 = length - 1;
  for(i = 1; i < length; i++) {
    old_rank1 = new_rank1;

    value = nondet();//a[i];
    for (j = i - 1; j >= 0 && nondet() > value; j--) {
      ;//a[j + 1] = a[j];
    }
    ;//a[j+1] = value;
    new_rank1 = length - (i + 1);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < length));
  }
}