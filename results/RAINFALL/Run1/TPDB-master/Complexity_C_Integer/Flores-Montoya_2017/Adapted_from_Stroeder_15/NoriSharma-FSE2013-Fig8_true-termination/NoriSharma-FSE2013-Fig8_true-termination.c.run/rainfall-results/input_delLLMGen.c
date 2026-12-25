
extern int __VERIFIER_nondet_int(void);

int foo(int c,int u,int v,int w,int x,int y,int z){
    u = x;
    v = y;
    w = z;
    c = 0;
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // (no snapshot before loop)
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    // (no assert before loop)
    while (x >= y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        c = c + 1;
        if (z > 1) {
            z = z - 1;
            x = x + z;
        } else {
            y = y + 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
