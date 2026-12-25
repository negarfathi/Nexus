
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (x > 0 && y > 0) {
        if (__VERIFIER_nondet_int() != 0) {
            if (x<y) {
                y = x - 1;
            } else {
                y = y - 1;
            }
            x = __VERIFIER_nondet_int();
        } else {
            if (x<y) {
                x = x - 1;
            } else {
                x = y - 1;
            }
            y = __VERIFIER_nondet_int();
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
