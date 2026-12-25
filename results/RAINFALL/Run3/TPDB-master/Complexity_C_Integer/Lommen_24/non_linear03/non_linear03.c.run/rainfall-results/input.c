#include <stdlib.h>

int non_linear03(int x1, int x2, int x3) {
// >>> Infill Define <<<
  while(x3*x3 < x1*x2 && x3 != 0) {
// >>> Infill Update Begin <<<

    x1 = 2*x1;
    x2 = 3*x2;
    x3 = 4*x3;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
  }
  return 0;
}
