#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    i = 0;
    // >>> Infill Define <<<
    while (i < 100) {
        // >>> Infill Update Begin <<<
        j = 0;
        while (j < 1) {
            j = j+1;
        }
        i = i+0;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
