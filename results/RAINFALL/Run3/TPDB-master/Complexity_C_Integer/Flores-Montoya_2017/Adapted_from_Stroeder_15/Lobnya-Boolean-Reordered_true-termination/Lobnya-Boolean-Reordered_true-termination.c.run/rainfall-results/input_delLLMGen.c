
extern int __VERIFIER_nondet_int(void);

int foo(int x,int b){
    if (x < 0) b = 0;                     // guard to ensure loop only runs when x >= 0
    while (b != 0) {
        b = __VERIFIER_nondet_int();
        x = x - 1;
        if (x >= 0) {
            b = 1;
        } else {
            b = 0;
        }
    }
    return 0;
}
