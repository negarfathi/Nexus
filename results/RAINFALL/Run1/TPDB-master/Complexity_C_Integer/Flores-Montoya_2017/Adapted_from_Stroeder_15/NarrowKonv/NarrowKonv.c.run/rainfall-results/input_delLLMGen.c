
extern int __VERIFIER_nondet_int(void);

int foo(int i,int range){
    range = 20;
    // >>> Infill Define <<<
    while (0 <= i && i <= range) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (!(0 == i && i == range)) {
            if (i == range) {
                i = 0;
                range = range-1;
            } else {
                i = i+1;
            }
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
