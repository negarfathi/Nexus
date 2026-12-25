
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    j = 1;
    i = 10000;
    // >>> Infill Define <<<
    while (i-j >= 1) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        j = j + 1;
        i = i - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
