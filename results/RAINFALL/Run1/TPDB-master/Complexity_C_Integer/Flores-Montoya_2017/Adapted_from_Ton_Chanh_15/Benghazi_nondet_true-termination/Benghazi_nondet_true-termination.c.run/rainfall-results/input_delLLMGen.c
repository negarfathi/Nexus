
extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Update Begin <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // >>> Infill Update End <<<
    }
    return 0;
}
