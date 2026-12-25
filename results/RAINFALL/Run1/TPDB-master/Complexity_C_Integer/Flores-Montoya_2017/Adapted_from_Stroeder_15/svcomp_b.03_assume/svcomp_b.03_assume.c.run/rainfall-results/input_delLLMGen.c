
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    while (x > 0 && x > y) {
        // >>> Infill Update Begin <<<
        y = y + x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
