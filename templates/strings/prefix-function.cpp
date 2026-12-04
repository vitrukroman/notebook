VI prefixFunc(string &str, string &t) {
  string s = t + "#" + str;
  int n = SZ(s);
  VI pi(n);
  pi[0] = 0;
  FOR(i, 1, n) {
    int j = pi[i - 1];
    while (j > 0 and s[j] != s[i]) j = pi[j - 1];
    if (s[j] == s[i]) j++;
    pi[i] = j;
  }
  return pi;
}
