
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int ell){
    // >>> Infill Define <<<
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        ell = i;
        i = j;
        j = ell + 1;
        k = k - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
