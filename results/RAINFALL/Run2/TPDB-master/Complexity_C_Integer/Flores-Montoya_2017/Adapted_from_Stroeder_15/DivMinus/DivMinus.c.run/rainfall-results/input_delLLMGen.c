
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    res = 0;
    // >>> Infill Define <<<
    while (x >= y && y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x-y;
        res = res + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
