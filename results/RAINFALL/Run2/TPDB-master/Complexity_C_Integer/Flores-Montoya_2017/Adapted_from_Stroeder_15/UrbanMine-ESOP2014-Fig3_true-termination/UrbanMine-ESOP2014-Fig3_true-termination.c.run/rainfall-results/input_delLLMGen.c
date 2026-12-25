
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    while (x != 0 && y > 0) {
        // >>> Infill Update Begin <<<
        // loop body
        if (x > 0) {
            if (__VERIFIER_nondet_int() != 0) {
                x = x - 1;
                y = __VERIFIER_nondet_int();
            } else {
                y = y - 1;
            }
        } else {
            if (__VERIFIER_nondet_int() != 0) {
                x = x + 1;
            } else {
                y = y - 1;
                x = __VERIFIER_nondet_int();
            }       
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
