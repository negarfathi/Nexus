
extern int __VERIFIER_nondet_int(void);

int foo(int x){
    while (x > 1) {
        x = x / 2;          // Modified to ensure termination
    }
    return 0;
}
