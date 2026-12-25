
extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    if (y > 0) {
        // >>> Infill Define <<<
        // >>> Infill Define End <<<
        while (x > 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update Begin End <<<
            if (x > y) {
                x = y;
            } else {
                x = x - 1;
            }
            c = c + 1;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
            // >>> Infill Assert End <<<
        }
    }
    return 0;
}
