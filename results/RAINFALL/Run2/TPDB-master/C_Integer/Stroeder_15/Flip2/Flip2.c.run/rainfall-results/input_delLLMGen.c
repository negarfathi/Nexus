
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    int t;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    t = 0;
    
    // >>> Infill Define <<<
    // >>> Infill Define <<<
    while (i > 0 && j > 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin <<<
        if (i < j) {
            t = i;
            i = j;
            j = t;
        } else {
            if (i > j) {
                j = i;
            } else {
                i = i-1;
            }
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        // >>> Infill Assert <<<
    }
    
    return 0;
}
