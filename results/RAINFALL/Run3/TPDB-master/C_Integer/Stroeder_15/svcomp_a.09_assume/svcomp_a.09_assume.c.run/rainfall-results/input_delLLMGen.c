
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (y > 0 && x >= z) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        z = z + y;
        // >>> Infill Assert <<<
    }
    return 0;
}
