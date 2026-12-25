
extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (y > 0) {
            q = q - y - 1;
        } else {
            q = q + y - 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
