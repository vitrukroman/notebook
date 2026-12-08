VI zFunction(string &str, string &t) {
  string s = t + "#" + str;
  int n = SZ(s);
  VI z(n);
  int l = 0, r = 0;
  FOR(i, 1, n) {
    if (i < r) z[i] = min(r - i, z[i - l]);
    while (i + z[i] < n and s[z[i]] == s[i + z[i]]) z[i]++;
    if (i + z[i] > r) {
      l = i;
      r = i + z[i];
    }
  }
  return z;
}
