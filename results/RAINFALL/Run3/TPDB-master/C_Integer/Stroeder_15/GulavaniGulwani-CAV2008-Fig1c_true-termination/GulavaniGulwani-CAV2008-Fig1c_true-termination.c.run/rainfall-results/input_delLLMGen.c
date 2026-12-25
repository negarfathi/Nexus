
/*
 * Program from Fig.1c of
 * 2008CAV - Gulavani,Gulwani - A Numerical Abstract Domain Based on Expression Abstraction and Max Operator with Application in Timing Analysis
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, i, n;
    x = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x < n) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = i + 1;
        x = x + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
