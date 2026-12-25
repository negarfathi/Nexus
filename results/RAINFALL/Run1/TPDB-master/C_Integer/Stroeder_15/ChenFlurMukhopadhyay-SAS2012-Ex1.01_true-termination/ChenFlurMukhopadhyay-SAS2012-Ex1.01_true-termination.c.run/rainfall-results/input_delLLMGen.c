
extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    int cnt = 0;
    while (x > 0) {
        cnt++;
        x = -2 * x + 10;
    }
    return 0;
}
