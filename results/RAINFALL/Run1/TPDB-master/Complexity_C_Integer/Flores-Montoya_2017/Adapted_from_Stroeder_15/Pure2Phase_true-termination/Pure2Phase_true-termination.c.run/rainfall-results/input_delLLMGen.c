
extern int __VERIFIER_nondet_int(void);

int foo(int y,int z){
    // >>> Infill Define <<<
    while (z >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        y = y - 1;
        if (y >= 0) {
            z = __VERIFIER_nondet_int();
        } else {
            z = z - 1;
        }
        // >>> Infill Assert <<<
    }
    return 0;
}
