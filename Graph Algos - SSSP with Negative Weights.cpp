#include <bits/stdc++.h>
#include "Graph Structures - Edge (weighted).cpp"
#include "Graph Structures - Incidence List.cpp"
using namespace std;
using ll = long long;
template <bool Directed, typename T, bool Index>
tuple<vector<T>, vector<wedge<T>>, vector<int>> sssp(graph<Directed, wedge<T>, Index>& g, int s) {
    vector<T> d(g.adj.size(), lim<T>::max());
    vector<wedge<T>> p(g.adj.size());
    vector<int> neg_cycle(g.adj.size());
    d[s] = 0;
    for(int _ : views::iota(0, g.size() - 1)) {
        for(const wedge<T>& e : g.edges) {
            if(d[e.v] > d[e.u] + e.w and d[e.u] != lim<T>::max()) {
                d[e.v] = d[e.u] + e.w;
                p[e.v] = e;
            }
        }
    }
    for(const wedge<T>& e : g.edges) {
        if(d[e.v] > d[e.u] + e.w and d[e.u] != lim<T>::max()) {
            neg_cycle[e.v] = true;
        }
    }
    for(int _ : views::iota(0, g.size() - 1)) {
        for(const wedge<T>& e : g.edges) {
            neg_cycle[e.v] |= neg_cycle[e.u];
        }
    }
    return {move(d), move(p), move(neg_cycle)};
}
