
extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int n,int b,int t){
    if (b >= 1) {
        t = 1;
    } else {
        t = -1;
    }
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x <= n) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (b >= 1) {
            x = x + t;
        } else {
            x = x - t;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
