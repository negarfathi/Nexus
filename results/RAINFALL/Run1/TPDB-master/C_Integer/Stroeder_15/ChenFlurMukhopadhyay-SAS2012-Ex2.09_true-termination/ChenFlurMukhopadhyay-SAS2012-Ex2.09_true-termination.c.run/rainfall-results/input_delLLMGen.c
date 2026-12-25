
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, n;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x > 0 && x < n) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = -x + y - 5;
        y = 2*y;
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
