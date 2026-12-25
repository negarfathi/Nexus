
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int i){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    i = i + 1;
    if (z > x) {
        x = x + 1;
    } else {
        z = z + 1;
    }
    // >>> Infill Assert <<<
    while (x < y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = i + 1;
        if (z > x) {
            x = x + 1;
        } else {
            z = z + 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
