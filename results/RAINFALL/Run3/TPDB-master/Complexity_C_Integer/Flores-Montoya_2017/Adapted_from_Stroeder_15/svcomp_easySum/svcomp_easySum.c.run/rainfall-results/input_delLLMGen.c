
extern int __VERIFIER_nondet_int(void);

int foo(int i,int sum,int bound){
    i = 0;
    sum = 0;
    // >>> Infill Define <<<
    while (i<bound) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        sum = sum + i;
        i = i + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
