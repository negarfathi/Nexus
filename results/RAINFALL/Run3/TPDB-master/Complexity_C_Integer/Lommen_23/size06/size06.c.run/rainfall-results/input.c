#include <stdlib.h>

int size06(int a, int b, int c) {
  if(a > 0) {
    while(c > 0) {
      a = a + c;
      c = c - 1;
    }
// >>> Infill Define <<<
    while(a < b*b) {
// >>> Infill Update Begin <<<

      a = a + c*c;
      b = b + 1;
      c = c + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    while(a > 0) {
      a = a - 1;
    }
  }
  return 0;
}
