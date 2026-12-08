struct Hash {
  int n;
  const int A;
  const int MOD;
  VI h;
  VI p;

  Hash(VI &s, int A, int MOD) : n(SZ(s)), A(A), MOD(MOD), h(n), p(n) {
    p[0] = 1;
    h[0] = s[0];
    FOR(i, 1, n) {
      p[i] = ((LL) p[i - 1] * A) % MOD;
      h[i] = ((LL) h[i - 1] * A + s[i]) % MOD;
    }
  }

  int hash(int l, int r) {
    int R = h[r];
    if (l == 0) return R;
    int L = ((LL) h[l - 1] * p[r - l + 1]) % MOD;
    return (R - L + MOD) % MOD;
  }

  int eq(int l1, int r1, int l2, int r2) {
    return hash(l1, r1) == hash(l2, r2);
  }
};

struct DoubleHash {
  Hash h1;
  Hash h2;

  DoubleHash(VI &s) : h1(s, 7777777, 198765433), h2(s, 77777777, 187654339) {
  }

  bool eq(int l1, int r1, int l2, int r2) {
    return h1.eq(l1, r1, l2, r2) and h2.eq(l1, r1, l2, r2);
  }
};
