#include <stdlib.h>

int size05(int a, int b, int c) {
  const long long K = 1LL << 62;
  long long old_rank1;
  long long new_rank1 = (long long)a - (long long)b * (long long)b + K;
  while(a > 0 && c != 0) {
    old_rank1 = new_rank1;
    a = a - b*b;
    b = b + c*c;
    new_rank1 = (long long)a - (long long)b * (long long)b + K;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a > 0 && c != 0));
  }
  while(b > 0) {
    b = b - 1;
  }
  return 0;
}
