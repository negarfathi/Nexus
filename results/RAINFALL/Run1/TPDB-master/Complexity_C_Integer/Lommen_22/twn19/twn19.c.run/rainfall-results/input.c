#include <stdlib.h>

int twn19(int a, int b, int c) {
  if(c > 0) {
// >>> Infill Define <<<
    while(a*a + c*c*c*c*c < b && a != 0) {
// >>> Infill Update Begin <<<

      a = -2*a;
      b = 3*b - 2*c*c*c;
      c = c;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
  }
  return 0;
}
