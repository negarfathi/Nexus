
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // >>> Infill Define <<<
    while (x >= 0 && y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        oldx = x;
        x = y - 1;
        y = oldx - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
