extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    // (No update needed here)
    // >>> Infill Update End <<<
    while (x > 0 && y > 0 && z > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (y > x) {
            y = z;
            x = __VERIFIER_nondet_int();
            z = x - 1;
        } else {
            z = z - 1;
            x = __VERIFIER_nondet_int();
            y = x - 1;
        }
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
