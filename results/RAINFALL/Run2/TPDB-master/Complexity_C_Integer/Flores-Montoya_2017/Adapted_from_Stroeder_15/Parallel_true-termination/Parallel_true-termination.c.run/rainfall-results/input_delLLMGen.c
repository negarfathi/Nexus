
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    while (x >= 0 || y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x >= 0) {
            x = x - 1;
        } else {
            y = y - 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
