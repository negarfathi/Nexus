
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int d){
    // >>> Infill Define <<<
    while (x>0 && y>0 && d>0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (__VERIFIER_nondet_int() != 0) {
            x = x - 1;
            d = __VERIFIER_nondet_int();
        } else {
            x = __VERIFIER_nondet_int();
            y = y - 1;
            d = d - 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
