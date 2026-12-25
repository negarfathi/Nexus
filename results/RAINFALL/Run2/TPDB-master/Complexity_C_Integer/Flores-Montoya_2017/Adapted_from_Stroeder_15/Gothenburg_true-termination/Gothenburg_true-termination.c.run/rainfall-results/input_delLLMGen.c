
extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int x,int y){
    if (a == b) {
        // >>> Infill Define <<<
        while (x >= 0 || y >= 0) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            x = x + a - b - 1;
            y = y + b - a - 1;
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
