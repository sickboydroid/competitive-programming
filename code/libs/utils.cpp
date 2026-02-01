int power(int base, int exponent) {
  int result = 1;
  while (exponent > 0) {
    if (exponent & 1)  // If exponent is odd
      result *= base;
    base *= base;
    exponent >>= 1;  // Divide exponent by 2
  }
  return result;
}

int power2(int exponent) { return i << exponent; }

void printBits(int n, int len) {
  string res;
  res.reserve(len);
  for (int i = 0; i < len; i++) {
    res += to_string(((n & (1 << i)) > 0));
  }
  reverse(res.begin(), res.end());
  cout << res << endl;
}
