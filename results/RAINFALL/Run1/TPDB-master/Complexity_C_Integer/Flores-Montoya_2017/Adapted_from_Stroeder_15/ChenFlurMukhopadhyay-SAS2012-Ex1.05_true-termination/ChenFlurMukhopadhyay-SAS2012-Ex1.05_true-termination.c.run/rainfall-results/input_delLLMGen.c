
extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    // >>> Infill Define <<<
    // >>> Infill Define End <<<
    while (x > 0 && 2*x <= oldx) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin End <<<
        oldx = x;
        x = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert End <<<
    }
    return 0;
}
