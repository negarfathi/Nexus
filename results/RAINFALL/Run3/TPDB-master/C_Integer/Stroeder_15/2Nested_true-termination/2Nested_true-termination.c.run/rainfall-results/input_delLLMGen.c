
/*
 * Date: 2012-08-10
 * Author: leike@informatik.uni-freiburg.de
 *
 * This program has the following 2-nested ranking function:
 * f_0(x, y) = y + 1
 * f_1(x, y) = x
 */

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y;
        y = y - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
