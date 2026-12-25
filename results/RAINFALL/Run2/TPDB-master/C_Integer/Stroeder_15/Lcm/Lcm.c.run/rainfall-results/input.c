#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    int am;
    int bm;
    am = a;
    bm = b;
    
// >>> Infill Define <<<
    while (am != bm) {
// >>> Infill Update Begin <<<

        if (am > bm) {
            bm = bm+b;
        } else {
            am = am+a;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }

    return 0;
}
