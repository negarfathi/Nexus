#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int bob;
    int samantha;
    int temp;
    bob = 13;
    samantha = 17;
    
// >>> Infill Define <<<
    while (bob + samantha < 100) {
// >>> Infill Update Begin <<<

        temp = bob;
        bob = samantha;
        samantha = temp;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    
    return 0;
}
