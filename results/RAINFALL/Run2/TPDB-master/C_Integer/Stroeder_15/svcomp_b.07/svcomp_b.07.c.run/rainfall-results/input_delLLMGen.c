
extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    while ((x > z) && (y > z)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x - 1;
        y = y - 1;
        c = c + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
