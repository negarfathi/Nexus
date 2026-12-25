
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    y = 2;
    res = 1;
    if (x < 0 || y < 1) { }
    else {
        // >>> Infill Define <<<
        while (x > y) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            y = y*y;
            res = 2*res;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
