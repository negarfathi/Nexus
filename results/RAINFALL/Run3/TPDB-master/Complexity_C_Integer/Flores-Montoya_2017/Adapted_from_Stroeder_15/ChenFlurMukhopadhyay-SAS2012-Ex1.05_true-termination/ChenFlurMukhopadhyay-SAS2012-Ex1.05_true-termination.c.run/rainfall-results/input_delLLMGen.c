
extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    // >>> Infill Define <<<
    while (x > 0 && 2*x <= oldx) {
        // >>> Infill Update Begin <<<
        oldx = x;
        x = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
