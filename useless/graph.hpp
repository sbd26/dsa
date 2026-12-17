#pragma once
#include<iostream>
#include<vector>
using std::vector;
using std::cout;
using std::cin;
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

template<typename T>
class dirgraph : public graph<T> {
  public:
    using graph<T>::edges;
    using graph<T>::n;
    using graph<T>::g;

    dirgraph(int _n) : graph<T>(_n) {};
    int add(int from, int to, T cost = 0){
      assert(0 <= from and from < n and 0 <= to and to < n);
      int id = edges.size();
      g[from].push_back(id);
      edges.push_back({from, to, cost});
      return id;
    }
};
