extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    while (i < 0 && i != -5) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (i != -5) {
            i = i+1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
