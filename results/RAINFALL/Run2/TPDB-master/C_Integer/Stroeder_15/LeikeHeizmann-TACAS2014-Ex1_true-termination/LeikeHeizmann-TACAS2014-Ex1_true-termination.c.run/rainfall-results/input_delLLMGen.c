
/*
 * Program from Example 1 of
 * 2014TACAS - Leike, Heizmann - Ranking Templates for Linear Loops
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int q, y;
    q = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (y > 0) {
            q = q - y - 1;
        } else {
            q = q + y - 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
