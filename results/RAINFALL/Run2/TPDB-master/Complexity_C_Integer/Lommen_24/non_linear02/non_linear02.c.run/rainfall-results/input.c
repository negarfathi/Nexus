#include <stdlib.h>

int non_linear02(int x1, int x2, int x3, int x4, int x5) {
// >>> Infill Define <<<
  while(x4*x4 - x3*x3*x3*x3*x3 < x5 && x4 != 0) {
// >>> Infill Update Begin <<<

    x1 = -1*x1;
    x2 = -1*x2;
    x4 = 4*x4;
    x5 = 9*x5 + x3*x3;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
  }
  return 0;
}
