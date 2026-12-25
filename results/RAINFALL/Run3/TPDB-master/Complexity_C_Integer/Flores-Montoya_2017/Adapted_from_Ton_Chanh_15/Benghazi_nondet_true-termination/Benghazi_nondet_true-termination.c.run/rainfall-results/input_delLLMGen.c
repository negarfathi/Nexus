
extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // (No additional updates needed for ranking variables)
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // Update ranking variables after program updates
        // >>> Infill Assert <<<
    }
    return 0;
}
