
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x > 0 && x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y + x;
        // >>> Infill Assert <<<
    }
    return 0;
}
