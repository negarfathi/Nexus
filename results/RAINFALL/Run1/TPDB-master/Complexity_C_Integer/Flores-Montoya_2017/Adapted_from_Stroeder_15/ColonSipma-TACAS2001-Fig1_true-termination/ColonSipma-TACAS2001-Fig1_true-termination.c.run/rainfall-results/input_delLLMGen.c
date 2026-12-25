
extern int __VERIFIER_nondet_int(void);

int foo(int k,int i,int j,int tmp){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
