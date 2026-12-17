#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::vector;

class segTree {
private:
  vector<int> tree;
  int n;

  void build(int root, int l, int r, const vector<int> &v) {
    if (l == r) {
      tree[root] = v[l];
      return;
    }
    int mid = (l + r) >> 1;
    int right = root + ((mid - l + 1) << 1);
    build(root + 1, l, mid, v);
    build(right, mid + 1, r, v);
    tree[root] = unite(tree[root + 1], tree[right]);
  }
  int unite(int &a, int &b) { return a + b; }

  int _query(int root, int l, int r, int ll, int rr) {
    if (l >= ll and r <= rr) {
      return tree[root];
    }
    if (r < ll or l > rr)
      return 0;
    int mid = (l + r) >> 1;
    int right_indx = root + ((mid - l + 1) << 1);
    return _query(root + 1, l, mid, ll, rr) +
           _query(right_indx, mid + 1, r, ll, rr);
  }
  void _update(int root, int l, int r, int indx, int nVal) {
    if (indx > r or indx < l)
      return;

    if (l == r) {
      tree[root] = nVal;
      return;
    }
    int mid = (l + r) >> 1;
    int right_indx = root + ((mid - l + 1) << 1);
    _update(root + 1, l, mid, indx, nVal);
    _update(right_indx, mid + 1, r, indx, nVal);
    tree[root] = unite(tree[root + 1], tree[right_indx]);
  }

public:
  segTree(const vector<int> &v) {
    n = v.size();
    assert(n > 0);
    tree.resize(2 * n - 1);
    build(0, 0, n - 1, v);
  }
  int query(int l, int r) { return _query(0, 0, n - 1, l, r); }
  void update(int indx, int val) { _update(0, 0, n - 1, indx, val); }
};

int main() {
  vector<int> v = {4, 5, 12, -1, 6, 8, 12};
  segTree Tree(v);
  int x, y;
  while (true) {
    cin >> x >> y;
    assert(x < y and y < v.size() and x >= 0);
    if (x == -1 or y == -1)
      break;
    cout << Tree.query(x, y) << "\n";
  }
  return 0;
}
