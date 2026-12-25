
extern int __VERIFIER_nondet_int(void);

int foo(int p,int q){
    // >>> Infill Define <<<
    while (q > 0 && p > 0 && p != q) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (q < p) {
            q = q - 1;
            p = __VERIFIER_nondet_int();
        } else {if (p < q) {
            p = p - 1;
            q = __VERIFIER_nondet_int();
        }}
        // >>> Infill Assert <<<
    }
    return 0;
}
