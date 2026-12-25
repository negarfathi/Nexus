#include <stdlib.h>

/*
 * Date: 06/07/2015
 * Created by: Ton Chanh Le (chanhle@comp.nus.edu.sg)
 * Adapted from Mysore_true-termination.c
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    int c;
    x = __VERIFIER_nondet_int();
    c = __VERIFIER_nondet_int();
    if (c < 0) {
        // >>> Infill Define <<<
        while (x + c >= 0) {
            // >>> Infill Update Begin <<<
            x = x - c;
            c = c - 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}