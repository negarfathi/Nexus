extern int __VERIFIER_nondet_int(void);
extern void __VERIFIER_assume(int);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (y < 1) {
        /* Assume that y is positive to guarantee termination */
        __VERIFIER_assume(y > 0);
        while (x >= 0) {
            x = x - y;
        }
    }
    return 0;
}
