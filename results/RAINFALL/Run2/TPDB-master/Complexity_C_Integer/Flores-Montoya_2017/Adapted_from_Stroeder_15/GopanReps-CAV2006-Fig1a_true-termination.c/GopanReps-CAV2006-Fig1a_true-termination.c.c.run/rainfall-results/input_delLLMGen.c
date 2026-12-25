
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    x = 0;
    y = 0;
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // (no code before loop)
    // >>> Infill Update End <<<
    while (y >= 0) {
        // >>> Infill Update Begin <<<
        if (x <= 50) {
            y = y + 1;
        } else {
            y = y - 1;
        }
        x = x + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
