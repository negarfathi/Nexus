
extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    // >>> Infill Update Begin <<<
    while (x > y) {
        // >>> Infill Update End <<<
        y = y+1;
        // >>> Infill Assert <<<
    }
    
    return 0;
}
