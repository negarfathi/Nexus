
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    x = 0;
    y = 0;
    // >>> Infill Define <<<
    while (y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x <= 50) {
            y = y + 1;
        } else {
            y = y - 1;
        }
        x = x + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
