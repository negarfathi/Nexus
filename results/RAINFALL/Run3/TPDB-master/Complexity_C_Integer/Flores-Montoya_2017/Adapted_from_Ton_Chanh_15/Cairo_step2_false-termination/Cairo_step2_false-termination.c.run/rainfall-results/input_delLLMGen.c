
extern int __VERIFIER_nondet_int(void);

int foo(int x){
    if (x > 0) {
        // >>> Infill Define <<<
        while (x != 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            x = x - 2;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
