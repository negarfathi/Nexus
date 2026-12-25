
extern int __VERIFIER_nondet_int(void);

int foo(int x,int b){
    // >>> Infill Define <<<
    while (b != 0) {
        // >>> Infill Update Begin <<<
        b = __VERIFIER_nondet_int();
        x = x - 1;
        if (x >= 0) {
            b = 1;
        } else {
            b = 0;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
