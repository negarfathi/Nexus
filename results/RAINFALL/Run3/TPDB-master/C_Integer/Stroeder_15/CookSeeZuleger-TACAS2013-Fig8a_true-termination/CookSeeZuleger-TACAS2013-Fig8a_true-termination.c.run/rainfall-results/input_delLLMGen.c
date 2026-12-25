
/*
 * Program depicted in Fig.8a of
 * 2013TACAS - Cook,See,Zuleger - Ramsey vs. Lexicographic Termination Proving
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // (no code needed here before loop)
    // >>> Infill Update End <<<
    while (x != 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x > 0) {
            x = x - 1;
        } else {
            x = x + 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
