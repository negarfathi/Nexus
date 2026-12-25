
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int t){
    // >>> Infill Define <<<
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = j;
        j = i + 1;
        k = k - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
