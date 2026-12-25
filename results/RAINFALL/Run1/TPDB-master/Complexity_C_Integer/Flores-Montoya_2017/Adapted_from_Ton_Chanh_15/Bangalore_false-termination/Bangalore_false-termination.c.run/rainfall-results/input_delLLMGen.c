
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (y < 1) {
        // >>> Infill Define <<<
        // >>> Infill Update Begin <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            x = x - y;
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
