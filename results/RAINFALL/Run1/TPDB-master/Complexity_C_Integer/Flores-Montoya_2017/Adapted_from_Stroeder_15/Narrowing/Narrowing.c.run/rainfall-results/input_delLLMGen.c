
extern int __VERIFIER_nondet_int(void);

int foo(int i,int range,int up){
    range = 20;
    up = 0;
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (0 <= i && i <= range) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (i == 0) {
            up = 1;
        }
        if (i == range) {
            up = 0;
        }
        if (up == 1) {
            i = i+1;
        }
        if (up == 0) {
            i = i-1;
        }
        if (i == range-2) {
            range = range-1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
