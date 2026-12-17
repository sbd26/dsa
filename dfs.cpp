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

template <class T>
class dfs_undirgraph : public undirgraph<T> {
  public:
    using undirgraph<T>::g;
    using undirgraph<T>::edges;
    using undirgraph<T>::n;
    vector<bool> visited;

    dfs_undirgraph(int N) : undirgraph<T>(N){
      visited = vector<bool> (N, false);
    }

    bool dfs(int source){
      return do_dfs(source, -1);
    }
  private:
    bool do_dfs (int source, int parent){
      visited[source] = true;
      for(int id : g[source]){
        auto &e = edges[id];
        int to = e.from ^ e.to ^ source;
        if (!visited[to]){
          return do_dfs(to, source);
        }
        if (to != parent){
          return true;
        }
      }

      return false;
    }
};


int main(){
  dfs_undirgraph<int> g(10);
  int from;
  int to;
  while(true){
    cin >> from >> to;
    if (from == -1 or to == -1) break;
    g.add(from, to);
  }
  cout << (g.dfs(0) ? "YES" : "NO") << "\n";
}
