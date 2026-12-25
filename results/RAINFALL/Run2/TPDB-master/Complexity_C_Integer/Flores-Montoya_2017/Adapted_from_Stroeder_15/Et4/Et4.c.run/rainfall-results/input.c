#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int c,int r){
    // >>> Infill Define <<<
    while ( (b - c >= 1) && (a == c)) {
        // >>> Infill Update Begin <<<
        r = __VERIFIER_nondet_int();
        b = 10;
        c = c + 1 + r;
        a = c;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}