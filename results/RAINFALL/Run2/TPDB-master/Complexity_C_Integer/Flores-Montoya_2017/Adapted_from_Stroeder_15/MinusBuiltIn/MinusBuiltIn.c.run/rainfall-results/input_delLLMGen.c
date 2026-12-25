
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    res = 0;
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = x+1;
        res = res+1;
        // >>> Infill Assert <<<
    }
    return 0;
}
