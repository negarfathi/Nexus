
extern int __VERIFIER_nondet_int(void);

int main() {
    int c, flag, x, y, z;
    c = 0;
    flag = 1;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while ((y < z) && (flag > 0)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if ((y > 0) && (x > 1)) {
            y = x*y;
        } else {
            if ((y > 0) && (x < -1)) {
                y = -x*y;
            } else {
                flag = 0;
            }
        }
        c = c + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
