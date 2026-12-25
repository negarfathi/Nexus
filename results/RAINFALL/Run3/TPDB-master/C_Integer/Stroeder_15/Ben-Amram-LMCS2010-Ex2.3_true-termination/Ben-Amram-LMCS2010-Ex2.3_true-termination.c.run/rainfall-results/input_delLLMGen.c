
/*
 * Program from Ex.2.3 of
 * 2010LMCS - Ben-Amram - Size-Change Termination, Monotonicity Constraints and Ranking Functions
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();

    // >>> Infill Define <<<
    // >>> Infill Define <<<
    while (x > 0 && y > 0 && z > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin <<<
        if (y > x) {
            y = z;
            x = __VERIFIER_nondet_int();
            z = x - 1;
        } else {
            z = z - 1;
            x = __VERIFIER_nondet_int();
            y = x - 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
