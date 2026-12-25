
extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    if (i < 0) i = 0; // ensure non‑negative

    while (i > 0) {
        i = i - 1;
    }
    return 0;
}
