#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int b){
    // >>> Infill Define <<<
    while (i != 1 && i != 0) {
        // >>> Infill Update Begin <<<
        i = i-2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
