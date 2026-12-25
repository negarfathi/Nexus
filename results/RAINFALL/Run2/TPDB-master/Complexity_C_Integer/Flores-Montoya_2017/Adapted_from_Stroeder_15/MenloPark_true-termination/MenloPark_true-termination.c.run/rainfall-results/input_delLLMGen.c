
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    y = 100;
    z = 1;
    // >>> Infill Define <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x - y;
        y = y - z;
        z = -z;
        // >>> Infill Assert <<<
    }
    return 0;
}
