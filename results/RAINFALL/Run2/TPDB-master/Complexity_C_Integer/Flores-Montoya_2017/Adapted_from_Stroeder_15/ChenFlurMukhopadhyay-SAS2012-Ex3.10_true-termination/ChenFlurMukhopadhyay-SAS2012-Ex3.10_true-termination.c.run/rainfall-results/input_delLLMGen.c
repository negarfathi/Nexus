
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    while (x >= 0 && x + y >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x + y + z;
        y = -z - 1;
        // >>> Infill Assert <<<
    }
    return 0;
}
