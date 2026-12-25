
extern int __VERIFIER_nondet_int(void);

int foo(int p,int q){
    // >>> Infill Define <<<
    while (q > 0 && p > 0 && p != q) {
        // >>> Infill Update Begin <<<
        if (q < p) {
            q = q - 1;
        } else {
            if (p < q) {
                p = p - 1;
            }
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
