
extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (a >= 1 && b >= 1) {

        a = 2*a;
        b = 3*b;

        // >>> Infill Assert <<<
    }
    // >>> Infill Update End <<<
    return 0;
}
