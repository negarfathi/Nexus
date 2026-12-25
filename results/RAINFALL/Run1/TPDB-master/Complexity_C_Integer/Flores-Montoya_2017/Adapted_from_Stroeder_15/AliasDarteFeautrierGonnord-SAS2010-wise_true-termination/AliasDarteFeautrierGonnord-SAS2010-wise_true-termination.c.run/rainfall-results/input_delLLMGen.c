
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x >= 0 && y >= 0) {
        // >>> Infill Define <<<
        while (x - y > 2 || y - x > 2) {
            // >>> Infill Update Begin <<<
            // >>> Infill Update End <<<
            if (x < y) {
                x = x + 1;
            } else {
                y = y + 1;
            }
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
