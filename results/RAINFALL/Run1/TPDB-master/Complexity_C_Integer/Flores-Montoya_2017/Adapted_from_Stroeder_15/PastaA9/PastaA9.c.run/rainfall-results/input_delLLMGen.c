
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (y > 0) {
        // >>> Infill Define <<<
        // >>> Infill Update Begin <<<
        while (x >= z) {
            // >>> Infill Update End <<<
            z = z+y;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
