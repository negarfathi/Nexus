extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int N){
    i = N;
    // >>> Infill Define <<<
    while (i > 0) {
        // >>> Infill Update Begin <<<

        if (j > 0) {
            j = j - 1;
        } else {
            j = N;
            i = i - 1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
