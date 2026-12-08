struct SegmentTree {
  int n;
  VI a, t;

  SegmentTree(VI &a) : a(a), n(SZ(a)) {
    int sz = 1;
    while (sz < n) sz <<= 1;
    t = VI(sz << 1);
    build();
  }

  int mn(int l, int r) {
    return mn(l, r, 0, 0, n);
  }

  int mn(int l, int r, int x, int lx, int rx) {
    if (l <= lx && rx <= r) return t[x];
    if (r <= lx || l >= rx) return INT_MAX;
    int mx = (rx + lx) >> 1;
    int minL = mn(l, r, x * 2 + 1, lx, mx);
    int minR = mn(l, r, x * 2 + 2, mx, rx);
    return min(minL, minR);
  }

  void set(int pos, int val) {
    set(pos, val, 0, 0, n);
  }

  void set(int pos, int val, int x, int lx, int rx) {
    if (rx - lx == 1) t[x] = val;
    else {
      int mx = (lx + rx) >> 1;
      if (pos < mx) set(pos, val, x * 2 + 1, lx, mx);
      else set(pos, val, x * 2 + 2, mx, rx);
      merge(x);
    }
  }

  void build() {
    build(0, 0, n);
  }

  void build(int x, int lx, int rx) {
    if (rx - lx == 1) t[x] = a[lx];
    else {
      int mx = (lx + rx) >> 1;
      build(x * 2 + 1, lx, mx);
      build(x * 2 + 2, mx, rx);
      merge(x);
    }
  }

  void merge(int x) {
    t[x] = min(t[x * 2 + 1], t[x * 2 + 2]);
  }
};
