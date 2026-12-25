
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int random){
    // >>> Infill Define <<<
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        random = __VERIFIER_nondet_int();
        if (random < 42) {
            x = x-1;
            random = __VERIFIER_nondet_int();
            y = random;
        } else {
            y = y-1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
