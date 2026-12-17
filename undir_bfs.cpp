#include<iostream>
#include<vector>
#include<cassert>
using std::vector;
using std::cin;
using std::cout;
using std::queue;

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

template <typename T>
class bfs_undirgraph : public undirgraph<T> {
  public:
    using undirgraph<T>::edges;
    using undirgraph<T>::n;
    using undirgraph<T>::g;
    vector<bool> visited;
    queue<T> q;

    bfs_undirgraph(int N) : undirgraph<T>(N){
      visited = vector<bool>(n, false);
    };

    void bfs(int start){
      visited[start] = true;
      q.push(start);
      while(q.size()){
        int front = q.front();
        q.pop();
        cout << front << " ";
        for (int id : g[front]){
          auto &e = edges[id];
          int to = e.from ^ e.to ^ front;
          if (!visited[to]){
            visited[to] = true;
            q.push(to);
          }
        }
      }
    }
};


int main(){
  bfs_undirgraph<int> g(20);
  int u, v;
  while(true){
    cin >> u >> v;
    if(u == -1 or v == -1) break;
    g.add(u, v);
  }
  g.bfs(0);

  return 0;
}
