#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
// >>> Infill Define <<<
while (i != 0) {
// >>> Infill Update Begin <<<

        if (-5 <= i && i <= 35) {
            if (i < 0) {
                if (i == -5) {
                    i = 0;
                } else {
                    i = -5;
                }
            } else {
                if (i > 30) {
                    i = 35;
                } else {
                    i = i-1;
                }   
            }                   
        } else {
            i = 0;
        }
// >>> Infill Update End <<<
// >>> Infill Assert <<<
    }
return 0;
}
