
int size05(int a, int b, int c) {
  const long long K = 1LL << 62;
  while(a > 0 && c != 0) {
    a = a - b*b;
    b = b + c*c;
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}
