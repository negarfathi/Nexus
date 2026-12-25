
/*
 * Date: 2012-02-18
 * Author: leike@informatik.uni-freiburg.de
 *
 * Ranking function: f(x, c) = x + c;
 * needs the for the lower bound to be able to depend on c.
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int c, x;
    x = __VERIFIER_nondet_int();
    c = __VERIFIER_nondet_int();
    if (c >= 2) {
        // >>> Infill Define <<<
        // >>> Infill Update Begin <<<
        while (x + c >= 0) {
            // >>> Infill Update End <<<
            x = x - c;
            c = c + 1;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
