#include<bits/stdc++.h>
using namespace std;

template <typename T>
class graph{
  public:
    struct edge{
      int from;
      int to;
      T cost;
    };
    vector<vector<int>> g;
    vector<edge> edges;
    int n;
    graph(int _n) : n(_n){
      edges.resize(n);
      g.resize(n);
    }
    virtual int add(int from, int to, T cost) = 0;
};

template<typename T>
class undirgraph : public graph<T> {
  public:
    using graph<T>::edges;
    using graph<T>::n;
    using graph<T>::g;

    undirgraph(int _n) : graph<T>(_n) {};
    int add(int from, int to, T cost = 0){
      assert(0 <= from and from < n and 0 <= to and to < n);
      int id = edges.size();
      g[from].push_back(id);
      g[to].push_back(id);
      edges.push_back({from, to, cost});
      return id;
    }
};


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

template <typename T>
vector<int> kruskals(const undirgraph<T> &g, T &ans){
  vector<int> order(g.edges.size());
  iota(order.begin(), order.end(), 0);
  sort(order.begin(), order.end(),[&g](int u, int v){
      return g.edges[u].cost < g.edges[v].cost;
      });
  ans = 0;
  vector<int> ansList;
  dsu d(g.n);
  for(int id : order){
    auto &e = g.edges[id];
    if (d.get(e.from) != d.get(e.to)){
      d.unite(e.from, e.to);
      ansList.push_back(id);
      ans += e.cost;
    }
  }
  return ansList;
}



int main(int arg, char * argv[]){
  undirgraph<int> g(10);
  int u, v, cost;
  while(true){
    cin >> u >> v >> cost;
    if (u == -1 or v == -1) break;
    g.add(u, v, cost);
  }
  int ans;
  auto ansList = kruskals(g, ans);
  cout << "Total cost = " << ans <<"\n";
  cout << "edges: " << "\n";
  for (int id : ansList){
    auto &e = g.edges[id];
    cout << e.from << " " << e.to << "\n"; 
  }
  return 0;
}
