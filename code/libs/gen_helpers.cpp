/************************* Hasing *****************************/

struct RollingHash {
  vi prefix;
  int base, mod;
  RollingHash(string& s, int base = 26, int mod = 1e9 + 7) : base(base), mod(mod) {
    int n = sz(s);
    prefix.assign(n + 1, 0);
    for (int i = 0; i < n; i++) {
      prefix[i + 1] = ((prefix[i] * 1ll * base) % mod + (s[i] - 'a' + 1)) % mod;
    }
  }

  int getHash(int l, int r) {
    return (prefix[r + 1] - (prefix[l] * 1ll * binExp(base, r - l + 1, mod)) % mod + mod) % mod;
  }

  // basePowLen = base ^ (r-l+1)
  int getHash(int l, int r, int basePowLen) {
    return (prefix[r + 1] - (prefix[l] * 1ll * basePowLen) % mod + mod) % mod;
  }
};

/************* Modular multiplicative inverse *****************/

int gcd(int a, int b) {
  a = abs(a), b = abs(b);
  if (a < b)
    swap(a, b);
  while (b != 0) {
    int r = a % b;
    a = b, b = r;
  }
  return a;
}

ll getModuleMultiplicativeInverse_brute(ll x, int m) {
  if (gcd(x, m) != 1)
    return -1;  // does not exist
  for (ll y = 1; y < m; y++) {
    if (((x * y) % m) == 1)
      return y;
  }
  return -1;
}

int binExp(int x, int p, int mod) {
  if (p == 0)
    return 1;
  ll res = x, base = 1;
  while (p > 1) {
    if (p & 1) {
      base *= res;
      base %= mod;
      p--;
      if (p == 0)
        break;
    }
    res *= res;
    res %= mod;
    p >>= 1;
  }
  return (base * res) % mod;
}

ll getModuleMultiplicativeInverse(int x, int mod) {
  // FLT: a^(m-1) congto 1 (mod m) if m is prime and a < m
  // thus a^(m-2) congto a^-1 (mod m)
  if (x >= mod || x <= 0 /* or mod is not prime */) {
    cout << "getInv(...): invalid parameters" << nl;
    return -1;
  }
  return binExp(x, mod - 2, mod);
}
/**********************************************/

// generates all primes [0,maxN)
const int maxN = 1e5 + 1;
bitset<maxN> isPrime;
// vi spf(maxN);
void generatePrimes() {
  isPrime[2] = false;
  for (int i = 3; i < maxN; i += 2)
    isPrime[i] = true;
  for (int i = 3; i < maxN; i += (i == 2 ? 1 : 2)) {
    if (isPrime[i]) {
      // spf[i] = i; // i is prime
      if ((ll)i * i >= maxN)
        continue;
      for (int j = i * i; j < maxN; j += i) {
        if (isPrime[j]) {
          // spf[j] = i;
          isPrime[j] = false;
        }
      }
    }
  }
}

vector<int> fasterFactors(int x) {
  if (x < 2)
    return {};
  vi res;
  while (x > 1) {
    res.pb(spf[x]);
    x /= spf[x];
    // use this if you need only the presence of prime factor
    // while (x > 1 && spf[x] == res.back())
    //   x /= spf[x];
  }
  return res;
}

/***************Utils**************/
int logCeil(const int& x) {
  if (x <= 1)
    return 0;
  int lg = 31 - __builtin_clz(x - 1);
  return lg + 1;
}
