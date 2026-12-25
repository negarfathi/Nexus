#include <stdlib.h>

int twn05(int a, int b, int c, int d, int e, int f) {
  if(f > 0) {
    a = d;
    b = e;
// >>> Infill Define <<<
    while(f > 0) {
// >>> Infill Update Begin <<<

      while(c > 0) {
        a = a + c;
        c = c - 1;
      }
      while(a < b*b && a > 0) {
        a = 5*a + c*c;
        b = 2*b;
      }
      a = d;
      b = e;
      c = f;
      f = f - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
  }
  return 0;
}
