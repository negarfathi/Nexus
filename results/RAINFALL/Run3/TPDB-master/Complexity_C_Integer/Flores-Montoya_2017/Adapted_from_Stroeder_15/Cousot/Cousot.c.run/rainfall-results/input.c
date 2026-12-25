#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    // >>> Infill Define <<<
    while (1) {
        // >>> Infill Update Begin <<<
        if (i < j) {
            i = i+4;
        } else {
            j = j+1;
            i = i+2;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}