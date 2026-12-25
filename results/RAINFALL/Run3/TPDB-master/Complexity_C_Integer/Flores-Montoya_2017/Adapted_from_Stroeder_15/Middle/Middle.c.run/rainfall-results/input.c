#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    // >>> Infill Define <<<
    while (i != j) {
        // >>> Infill Update Begin <<<
        i = i-1;
        j = j+1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}