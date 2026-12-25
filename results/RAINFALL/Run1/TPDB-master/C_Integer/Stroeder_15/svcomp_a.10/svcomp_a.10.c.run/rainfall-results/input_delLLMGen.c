
extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    while (!(x == y)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x > y) {
            y = y + 1;
        } else {
            x = x + 1;
        }
        c = c + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
