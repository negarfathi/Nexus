
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x < y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + 1;
        y = z;
        // >>> Infill Assert <<<
    }
    return 0;
}
