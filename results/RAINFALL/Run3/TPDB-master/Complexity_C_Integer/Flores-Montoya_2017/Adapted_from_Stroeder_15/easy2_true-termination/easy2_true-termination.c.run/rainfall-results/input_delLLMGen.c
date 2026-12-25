
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    x = 12;
    y = 0;
    // >>> Infill Define <<<
    while (z > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + 1;
        y = y - 1;
        z = z - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
