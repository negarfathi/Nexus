
extern int __VERIFIER_nondet_int(void);

int foo(int x, int y) {
    //@ assert(y < 0); // precondition for termination
    if (y >= 0) return 0; // guard against non‑termination


    while (x > 0) {
        x = x + y;

    }
    return 0;
}
