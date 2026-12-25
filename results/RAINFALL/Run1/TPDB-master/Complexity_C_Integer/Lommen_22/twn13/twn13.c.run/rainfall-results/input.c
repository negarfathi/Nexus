#include <stdlib.h>

int twn13(int a, int b, int c) {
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
    return 0;
}
