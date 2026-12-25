#include <stdlib.h>

int size08(int a, int b, int c) {
  if (c < 0) {
// >>> Infill Define <<<
    while(a + b*b > 0) {
// >>> Infill Update Begin <<<

        a = a + b*b*c;
        b = b - 2*c*c;
        c = c;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
      }
    }
    b = b*b;
    while(b > 0) {
      b = b - 1;
    }
    return 0;
}
