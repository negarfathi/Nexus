
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int r){
    r = 1;
    // >>> Infill Define <<<
    while (y > 0) {
        // >>> Infill Update Begin <<<
        r = r*x;
        y = y - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
