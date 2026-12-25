

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, r;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    r = 1;
    // >>> Infill Define <<<
    while (y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        r = r*x;
        y = y - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
