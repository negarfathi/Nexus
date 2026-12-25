
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y;
        y = (-2)*y - 1;
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
