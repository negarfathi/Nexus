
extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    a = - __VERIFIER_nondet_int();
    b = - __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    while (a > b) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        b = b + a;
        a = a + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
