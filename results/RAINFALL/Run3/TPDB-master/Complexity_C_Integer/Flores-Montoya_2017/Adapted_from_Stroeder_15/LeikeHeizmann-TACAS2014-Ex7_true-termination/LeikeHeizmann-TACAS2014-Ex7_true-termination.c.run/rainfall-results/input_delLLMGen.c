
extern int __VERIFIER_nondet_int(void);

int foo(int q,int z){
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        q = q + z - 1;
        z = -z;
        // >>> Infill Assert <<<
    }
    return 0;
}
