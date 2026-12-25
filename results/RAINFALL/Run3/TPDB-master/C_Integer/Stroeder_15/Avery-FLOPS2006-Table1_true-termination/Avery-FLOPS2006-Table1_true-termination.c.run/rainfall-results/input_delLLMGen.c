
/*
 * Program from Table 1 of
 * 2006FLOPS - James Avery - Size-Change Termination and Bound Analysis
 *
 * Date: 18.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z, i;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = 0;
    i = x;
    if (y > 0 && x > 0) {
        // >>> Infill Define <<<
        while (i > 0) {
            // >>> Infill Update Begin <<<
            i = i - 1;
            z = z + 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
        while (i < y) {
            i = i + 1;
            z = z - 1;
        }
    }
    return 0;
}
