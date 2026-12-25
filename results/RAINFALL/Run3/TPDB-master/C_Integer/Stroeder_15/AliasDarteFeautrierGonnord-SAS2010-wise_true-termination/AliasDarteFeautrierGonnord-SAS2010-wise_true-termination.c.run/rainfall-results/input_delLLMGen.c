
/*
 * Program used in the experimental evaluation of the following paper.
 * 2010SAS - Alias,Darte,Feautrier,Gonnord, Multi-dimensional Rankings, Program Termination, and Complexity Bounds of Flowchart Programs
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (x >= 0 && y >= 0) {
        // >>> Infill Define <<<
        while (x - y > 2 || y - x > 2) {
            // >>> Infill Update Begin <<<
            if (x < y) {
                x = x + 1;
            } else {
                y = y + 1;
            }
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
