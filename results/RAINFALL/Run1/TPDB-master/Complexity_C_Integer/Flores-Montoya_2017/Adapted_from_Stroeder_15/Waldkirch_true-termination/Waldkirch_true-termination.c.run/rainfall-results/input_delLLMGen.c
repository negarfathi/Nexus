
extern int __VERIFIER_nondet_int(void);

int foo(int x){
    x = 0;
    // >>> Infill Define <<<
    // >>> Infill Define End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin End <<<
        x = x - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert End <<<
    }
    return 0;
}
