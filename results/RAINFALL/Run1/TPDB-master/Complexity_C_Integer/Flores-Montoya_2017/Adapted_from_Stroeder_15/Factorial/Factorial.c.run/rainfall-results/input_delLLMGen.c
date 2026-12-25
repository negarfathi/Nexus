
extern int __VERIFIER_nondet_int(void);

int foo(int j,int i,int fac){
    i = 1;
    fac = 1;
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (fac != j) {
        // >>> Infill Update End <<<
        fac = fac * i;
        i = i+1;
        // >>> Infill Assert <<<
    }
    return 0;
}
