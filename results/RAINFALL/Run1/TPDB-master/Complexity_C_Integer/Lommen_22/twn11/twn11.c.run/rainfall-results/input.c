#include <stdlib.h>

int twn11(int a, int b, int c) {
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 4*b*b + a + b + c;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    a = a + 8*a*b*b + 16*b*b*b + 16*b*b*c;
    b = b - a*a - 4*a*b - 4*a*c - 4*b*b - 8*b*c - 4*c*c;
    c = c - 4*a*b*b - 8*b*b*b - 8*b*b*c + a*a + 4*a*b + 4*a*c + 4*b*b + 8*b*c + 4*c*c;
    new_rank1 = 4*b*b + a + b + c;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(4*b*b + a + b + c > 0));
    return 0;
}
