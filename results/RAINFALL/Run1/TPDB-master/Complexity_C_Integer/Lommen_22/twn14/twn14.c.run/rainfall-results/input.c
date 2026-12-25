#include <stdlib.h>

int twn14(int a, int b, int c, int d, int e) {
  while(a > 0) {
    b = a;
    c = e;
    if(d > 0) {
// >>> Infill Define <<<
      while (b != 0 && b*b + d*d*d*d*d < c) {
// >>> Infill Update Begin <<<

        b = -2*b;
        c = 3*c - d*d*d;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
      }
    }
    a = a - 1;
  }
  return 0;
}
