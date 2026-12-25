
extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (x != y) {
        if (x > y) {
            y = y+1;
        } else {
            x = x+1;
        }
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
    }
    
    return 0;
}
