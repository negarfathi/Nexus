
extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // body
        x = x - 1;
        c = c + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
