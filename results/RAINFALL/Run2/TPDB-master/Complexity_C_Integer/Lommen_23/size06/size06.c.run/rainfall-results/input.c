#include <stdlib.h>

int size06(int a, int b, int c) {
  if(a > 0) {
// >>> Infill Define <<<
    while(c > 0) {
// >>> Infill Update Begin <<<

      a = a + c;
      c = c - 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    while(a < b*b) {
      a = a + c*c;
      b = b + 1;
      c = c + 1;
    }
    while(a > 0) {
      a = a - 1;
    }
  }
  return 0;
}
