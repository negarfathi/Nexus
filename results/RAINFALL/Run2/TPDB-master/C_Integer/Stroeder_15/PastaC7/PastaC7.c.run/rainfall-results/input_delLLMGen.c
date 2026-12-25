
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    int k;
    int t;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    k = __VERIFIER_nondet_int();
    
// >>> Infill Define <<<
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        i = j;
        j = i + 1;
        k = k - 1;
        // >>> Infill Assert <<<
    }
    
    return 0;
}
