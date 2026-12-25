
extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    while ((x > y) && (x > z)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y + 1;
        z = z + 1;
        c = c + 1;
        // Update new ranks
        // >>> Infill Assert <<<
    }
    return 0;
}
