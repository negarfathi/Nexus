#include <stdlib.h>

/*
 * Terminating Program for x < -5 OR 0 <= x <= 30 OR x > 35
 * (from benchmarks of) 2008TAP - Velroyen,Rummer - Non-Termination Checking for Imperative Programs
 *
 * Date: 18.12.2013
 * Author: urban@di.ens.fr
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    // >>> Infill Define <<<
    while (x!=0) {
        // >>> Infill Update Begin <<<
        if (-5 <= x && x <= 35) {
            if (x < 0) {
                x = -5;
            } else {
                if (x > 30) {
                    x = 35;
                } else {
                    x = x - 1;
                }
            }
        } else {
            x = 0;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}