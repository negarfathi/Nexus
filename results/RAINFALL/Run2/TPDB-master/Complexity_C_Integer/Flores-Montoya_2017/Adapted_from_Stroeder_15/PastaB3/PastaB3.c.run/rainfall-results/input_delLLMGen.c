
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x > 0) {
        // >>> Infill Define <<<
        while (x > y) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            y = x+y;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
