
extern int __VERIFIER_nondet_int(void);

int foo(int i,int c){
    i = 0;
    c = 0;
    // >>> Infill Define <<<
    while (i < 20) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = i + 1;
        if (i <= 10) {
        } else {
            c = c + 1;
        }
        // Update ranking variables after loop body
        // >>> Infill Assert <<<
    }
    return 0;
}
