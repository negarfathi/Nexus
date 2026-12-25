#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    j = 0;
    i = 0;
    // >>> Infill Define <<<
    while (i <= j) {
        // >>> Infill Update Begin <<<
        if (j-i < 1) { j = j+2; }
        i = i+1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}