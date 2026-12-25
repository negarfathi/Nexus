#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();  
// >>> Infill Define <<<
    while (x > 0) {
// >>> Infill Update Begin <<<

        x = x + y;
        y = y + 1;
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
    return 0;
}
