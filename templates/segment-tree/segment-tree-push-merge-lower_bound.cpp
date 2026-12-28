const int n = 500'001;

struct SegmentTree {
  VI op, mx;

  SegmentTree() {
    int sz = 1;
    while (sz < n)
      sz <<= 1;
    op = VI(sz << 1);
    mx = VI(sz << 1);
    build();
  }

  void merge(int x) { mx[x] = max(mx[x * 2 + 1], mx[x * 2 + 2]); }
  void push(int x) {
    op[x * 2 + 1] += op[x];
    op[x * 2 + 2] += op[x];
    mx[x * 2 + 1] += op[x];
    mx[x * 2 + 2] += op[x];
    op[x] = 0;
  }
  void build() { build(0, 0, n); }
  void build(int x, int xl, int xr) {
    if (xr - xl == 1)
      mx[x] = xl;
    else {
      int xm = (xl + xr) >> 1;
      build(x * 2 + 1, xl, xm);
      build(x * 2 + 2, xm, xr);
      merge(x);
    }
  }
  void inc(int l, int r) { inc(l, r, 0, 0, n); }
  void inc(int l, int r, int x, int xl, int xr) {
    if (l >= xr or r <= xl)
      return;
    if (l <= xl and xr <= r) {
      mx[x]++;
      op[x]++;
      return;
    }
    push(x);
    int xm = (xl + xr) >> 1;
    inc(l, r, x * 2 + 1, xl, xm);
    inc(l, r, x * 2 + 2, xm, xr);
    merge(x);
  }
    int get(int pos) { return get(pos, 0, 0, n); }

    int get(int pos, int x, int xl, int xr) {
      if (xr - xl == 1)
        return mx[x];
      push(x);
      int xm = (xl + xr) >> 1;
      if (pos < xm)
        return get(pos, x * 2 + 1, xl, xm);
      return get(pos, x * 2 + 2, xm, xr);
    }
  int lower_bound(int val) { return lower_bound(val, 0, 0, n); }
  int lower_bound(int val, int x, int xl, int xr) {
    if (xr - xl == 1) {
      if (mx[x] >= val)
        return xl;
      return n;
    }
    push(x);
    int xm = (xl + xr) >> 1;
    if (mx[x * 2 + 1] >= val)
      return lower_bound(val, x * 2 + 1, xl, xm);
    return lower_bound(val, x * 2 + 2, xm, xr);
  }
};
