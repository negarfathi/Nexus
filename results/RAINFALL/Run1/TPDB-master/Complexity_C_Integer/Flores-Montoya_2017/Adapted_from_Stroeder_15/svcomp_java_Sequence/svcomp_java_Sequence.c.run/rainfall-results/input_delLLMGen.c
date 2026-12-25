
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int c){
    c = 0;
    i = 0;
    // >>> Infill Define <<<
    while (i < 100) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        c = c + 1;
        i = i + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    j = 5;
    while (j < 21) {
        c = c + 1;
        j = j + 3;
    }
    return 0;
}
