
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    while (x + y >= 0 && x <= z) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = 2*x + y;
        y = y + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
