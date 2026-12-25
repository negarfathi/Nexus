
/*
 * Date: 2014-03-24
 * Author: heizmann@informatik.uni-freiburg.de
 *
 * Simple program that has a 2-phase ranking function but no
 * 2-nested ranking function.
 *
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int y, z;
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (z >= 0) {
        // >>> Infill Update End <<<
        y = y - 1;
        if (y >= 0) {
            z = __VERIFIER_nondet_int();
        } else {
            z = z - 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
