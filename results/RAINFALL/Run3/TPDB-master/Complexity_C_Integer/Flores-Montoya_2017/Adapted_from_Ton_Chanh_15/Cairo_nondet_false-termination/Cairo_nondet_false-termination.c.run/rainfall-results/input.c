#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
if (x > __VERIFIER_nondet_int()) {
    // >>> Infill Define <<<
    while (x != 0) {
        // >>> Infill Update Begin <<<
        x = x - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
}
return 0;
}