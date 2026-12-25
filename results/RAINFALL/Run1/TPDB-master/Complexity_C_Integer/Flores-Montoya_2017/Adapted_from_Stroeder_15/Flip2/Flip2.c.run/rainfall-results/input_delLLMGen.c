
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int t){
    t = 0;
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // >>> Infill Update End <<<
    while (i > 0 && j > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (i < j) {
            t = i;
            i = j;
            j = t;
        } else {
            if (i > j) {
                j = i;
            } else {
                i = i-1;
            }
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
