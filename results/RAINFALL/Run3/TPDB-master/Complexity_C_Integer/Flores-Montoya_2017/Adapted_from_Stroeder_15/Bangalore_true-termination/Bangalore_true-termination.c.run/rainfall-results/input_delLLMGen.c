
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (y >= 1) {
        // >>> Infill Define <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            x = x - y;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
