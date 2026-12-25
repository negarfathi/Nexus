
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    while (x + y >= 0 && x <= z) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = 2*x + y;
        y = y + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
