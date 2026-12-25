
extern int __VERIFIER_nondet_int(void);

int foo(int x,int i,int n,int m){
    // >>> Infill Define <<<
    while (x < n) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = i + 1;
        x = x + 1;
        // >>> Infill Assert <<<
    }
    while (x < m) {
        i = i + 1;
        x = x + 1;
    }
    return 0;
}
