
extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y,int z){
    c = 0;
    // >>> Infill Define <<<
    while ((x > z) || (y > z)) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        if (x > z) {
            x = x - 1;
        } else {
            if (y > z) {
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
