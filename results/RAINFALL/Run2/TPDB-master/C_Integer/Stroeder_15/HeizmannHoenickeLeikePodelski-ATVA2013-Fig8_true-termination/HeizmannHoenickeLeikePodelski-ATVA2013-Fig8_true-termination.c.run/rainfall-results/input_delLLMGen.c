
/*
 * Program from Figure 8 of
 * 2013ATVA - Heizmann, Hoenicke, Leike, Podelski - Linear Ranking for Linear Lasso Programs
 *
 * Date: 2014-06-29
 * Author: Jan Leike
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (2*y >= 1) {
        // >>> Infill Define <<<
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            x = x - 2*y + 1;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
