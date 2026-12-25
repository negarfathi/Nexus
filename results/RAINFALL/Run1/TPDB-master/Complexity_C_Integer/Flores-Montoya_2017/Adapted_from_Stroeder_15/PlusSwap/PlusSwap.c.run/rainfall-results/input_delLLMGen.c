
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int res){
    res = 0;
    // >>> Infill Define <<<
    while (y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        z = x;
        x = y-1;
        y = z;
        res = res+1;
        // >>> Infill Assert <<<
    }
    res = res + x;
    return 0;
}
