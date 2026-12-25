#include <stdlib.h>

int nondet();

void speed_pldi10_ex3(int n)
{
  while (n>0) {
    n=n-1;
// >>> Infill Define <<<
    while (n>0) {
// >>> Infill Update Begin <<<

      if (nondet()>0) break;
      n=n-1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
  }
}

