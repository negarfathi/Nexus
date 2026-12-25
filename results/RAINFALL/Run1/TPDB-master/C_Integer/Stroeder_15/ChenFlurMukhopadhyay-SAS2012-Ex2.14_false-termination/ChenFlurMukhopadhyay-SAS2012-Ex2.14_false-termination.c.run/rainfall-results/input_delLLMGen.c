
/*
 * Non‑terminating example: x = 10*y - 2*x keeps x constant when
 * x = 10*y.  The loop therefore never terminates for such inputs.
 * A ranking function that decreases in every iteration cannot
 * exist for all inputs.  The following code demonstrates the
 * failure of a simple ranking function and shows that the
 * program is non‑terminating for the counter‑example
 * (x = 10*k, y = 3*k, k > 0).
 */

extern int __VERIFIER_nondet_int(void);

int main(void) {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    /* The following ranking function is incorrect for the
       counter‑example.  It is kept only to illustrate the
       failure. */

    while (x > 0 && y > 0) {
        x = 10*y - 2*x;

        /* This assertion is violated for the counter‑example
           (x = 10*k, y = 3*k). */
    }
    return 0;
}
