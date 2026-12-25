
extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (i >= -5 && i <= 5) {

        if (i > 0) {
            i = i-1;
        }
        if (i < 0) {
            i = i+1;
        }

        // >>> Infill Assert <<<
    }
    // >>> Infill Update End <<<
    return 0;
}
