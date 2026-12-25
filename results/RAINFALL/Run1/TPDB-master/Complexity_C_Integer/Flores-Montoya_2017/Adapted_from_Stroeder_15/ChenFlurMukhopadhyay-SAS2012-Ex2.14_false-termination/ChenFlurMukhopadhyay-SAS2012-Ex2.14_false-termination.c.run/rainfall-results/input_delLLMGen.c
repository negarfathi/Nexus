
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    // Phase 1: use the distance from the fixed point 5*y
    // Phase 2: keep the current value of y (constant during the loop)
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = 10*y - 2*x;
        // >>> Infill Assert <<<
    }
    return 0;
}
