
/*
 * Date: 2014-06-26
 * Author: leike@informatik.uni-freiburg.de
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        if (__VERIFIER_nondet_int() != 0) {
            x = x + 1;
        } else {
            if (__VERIFIER_nondet_int() != 0) {
                x = x + 2;
            } else {
                if (__VERIFIER_nondet_int() != 0) {
                    x = x + 3;
                } else {
                    if (__VERIFIER_nondet_int() != 0) {
                        x = x + 4;
                    } else {
                        x = -1;
                    }
                }
            }
        }
        // Update ranking after body
    }
    return 0;
}
