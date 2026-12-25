
extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
    c = 0;
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + 1;
        y = y + 2;
        c = c + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
