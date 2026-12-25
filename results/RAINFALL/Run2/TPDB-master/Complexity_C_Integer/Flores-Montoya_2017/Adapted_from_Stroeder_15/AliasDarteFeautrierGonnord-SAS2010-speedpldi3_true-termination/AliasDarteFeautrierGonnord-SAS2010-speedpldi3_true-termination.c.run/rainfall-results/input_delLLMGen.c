
extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int m,int n){
    if (m > 0 && n > m) {
        i = 0;
        j = 0;
        // >>> Infill Define <<<
        while (i < n) {
            // >>> Infill Update Begin <<<
            // body
            if (j < m) {
                j = j + 1;
            } else {
                j = 0;
                i = i + 1;
            }
            // >>> Infill Update End <<<
            // >>> Infill Assert <<<
        }
    }
    return 0;
}
