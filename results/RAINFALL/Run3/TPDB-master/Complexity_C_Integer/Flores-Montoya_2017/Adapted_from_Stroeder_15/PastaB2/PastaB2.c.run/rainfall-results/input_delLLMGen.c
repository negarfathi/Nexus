
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    while (x > y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x-1;
        y = y+1;
        // >>> Infill Assert <<<
    }
    return 0;
}
