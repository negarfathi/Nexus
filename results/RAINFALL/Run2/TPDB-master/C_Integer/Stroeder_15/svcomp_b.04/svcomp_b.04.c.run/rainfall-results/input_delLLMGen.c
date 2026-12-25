
extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, tmp;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    tmp = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        tmp = x;
        x = y;
        y = tmp;
        // >>> Infill Assert <<<
    }
    return 0;
}
