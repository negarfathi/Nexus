#include <stdlib.h>

int twn11(int a, int b, int c) {
    // >>> Infill Define <<<
    while(4*b*b+a+b+c > 0) {
        // >>> Infill Update Begin <<<
        a = a + 8*a*b*b + 16*b*b*b + 16*b*b*c;
        b = b - a*a - 4*a*b - 4*a*c - 4*b*b - 8*b*c - 4*c*c;
        c = c - 4*a*b*b - 8*b*b*b - 8*b*b*c + a*a + 4*a*b + 4*a*c + 4*b*b + 8*b*c + 4*c*c;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
