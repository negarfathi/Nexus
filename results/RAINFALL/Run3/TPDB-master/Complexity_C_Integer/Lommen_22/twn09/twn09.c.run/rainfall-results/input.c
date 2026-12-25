#include <stdlib.h>

int twn09(int a, int b, int c) {
  if(a > 0) {
    while(c > 0) {
        a = a + c;
        c = c - 1;
    }
    if(c <= 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = b*b - a;
        while(a < b*b) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            c = -2*b;
            a = 5*a;
            c = b + c;
            a = a + c*c*c*c;
            b = 2*b;
            c = b + c;
            new_rank1 = b*b - a;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(a < b*b));
        }
    }
  }
  return 0;
}
