#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    j = 100;
    i = 0;
    // >>> Infill Define <<<
    while (i < j) {
        // >>> Infill Update Begin <<<
        j = j+1;
        i = i+1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}