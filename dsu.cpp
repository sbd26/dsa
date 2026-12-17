class dsu {
public:
  vector<int> p;
  int n;
  dsu(int _n) : n(_n) {
    p.resize(n);
    iota(p.begin(), p.end(), 0);
  }
  bool unite(int u, int v) {
    u = get(u);
    v = get(v);
    if (u != v) {
      p[u] = v;
      return true;
    }
    return false;
  }
  int get(int u) { 
    return (p[u] == u ? u : (p[u] = get(p[u]))); 
  }
};
