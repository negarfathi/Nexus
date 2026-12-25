#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from Cairo_true-termination.c
 */


extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    x = __VERIFIER_nondet_int();
    if (x > __VERIFIER_nondet_int()) {
        while (x != 0) {
            // >>> Infill Define <<<
            while (x != 0) {
                // >>> Infill Update Begin <<<
                x = x - 1;
                // >>> Infill Update End <<<
                // >>> Infill Assert <<<
            }
        }
    }
    return 0;
}
