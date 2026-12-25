
extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    while (i > 10) {
        // >>> Infill Update Begin <<<
        // loop body
        if (i == 25) {
            i = 30;
        }
        if (i <= 30) {
            i = i-1;
        } else {
            i = 20;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
