
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y;
        y = y - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
