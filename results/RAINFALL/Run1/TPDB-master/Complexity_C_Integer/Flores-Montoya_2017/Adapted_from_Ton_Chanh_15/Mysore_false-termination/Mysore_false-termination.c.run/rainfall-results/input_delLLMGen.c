
extern int __VERIFIER_nondet_int(void);

int foo(int x,int c){
if (c < 0) {
    // >>> Infill Define <<<
    while (x + c >= 0) {
        // >>> Infill Update Begin <<<
        // >>> Infill Update End <<<
        x = x - c;
        c = c - 1;
        // >>> Infill Assert <<<
    }
}
return 0;
}
