
extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
    c = 0;
    // >>> Infill Define <<<
    while ((x > 0) || (y > 0)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x > 0) {
            x = x - 1;
        } else {
            if (y > 0) {
                y = y - 1;
            } else {
                
            }
        }
        c = c + 1;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    return 0;
}
