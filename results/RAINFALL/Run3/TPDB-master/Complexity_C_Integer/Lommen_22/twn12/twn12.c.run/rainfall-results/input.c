#include <stdlib.h>

int twn12(int a, int b, int c) {
    // >>> Infill Define <<<
    while(a + b*b > 0) {
        // >>> Infill Update Begin <<<
        a = a + b*b*c;
        b = b - 2*c*c;
        c = c;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}