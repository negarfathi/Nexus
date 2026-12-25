
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    if (i < 0) i = 0;                 // ensure non‑negative start


    while (i != 0) {

        if (i > 30) {
            i = 35;                    // clamp to upper bound
        } else if (i < 0) {
            i = -5;                    // clamp to lower bound
        } else {
            i = i - 1;                 // decrement
        }


    }

    return 0;
}
