
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x >= 0 && x + y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y + z;
        y = -z - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
