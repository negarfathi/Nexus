
extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    d1 = 73;
    d2 = 74;
    // >>> Infill Define <<<
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
