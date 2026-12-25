
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int tmp){
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        tmp = x;
        x = y;
        y = tmp;
        // >>> Infill Assert <<<
    }
    return 0;
}
