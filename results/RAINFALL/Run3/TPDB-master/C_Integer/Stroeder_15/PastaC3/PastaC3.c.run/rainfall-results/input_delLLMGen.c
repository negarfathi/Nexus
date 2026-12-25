
extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    // >>> Infill Define <<<
    while (x < y) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update Begin <<<
        if (x < z) {
            x = x+1;
        } else {
            z = z+1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    
    return 0;
}
