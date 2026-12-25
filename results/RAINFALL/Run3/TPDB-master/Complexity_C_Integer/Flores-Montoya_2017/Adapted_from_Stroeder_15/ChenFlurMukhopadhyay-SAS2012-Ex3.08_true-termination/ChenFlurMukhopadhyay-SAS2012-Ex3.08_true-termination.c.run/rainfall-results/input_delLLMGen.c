
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    while (x - y > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = -x + y;
        y = z;
        z = z;
        z = z + 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
