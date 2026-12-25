
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    while (x > y && x > z) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y+1;
        z = z+1;
        // >>> Infill Assert <<<
    }
    return 0;
}
