#include <bits/stdc++.h>
using ll = long long;
constexpr int stb_n = 1 << 18;

struct node {
    ll best_prefix;
    ll best_sufix;
    ll best_infix;
    ll sum_all;
};

node merge(node l, node r) {
    return node{
        .best_prefix = std::max({
            l.best_prefix, 
            l.sum_all + r.best_prefix, 
            l.sum_all + r.sum_all
        }),
        .best_sufix = std::max({
            r.best_sufix,
            l.best_sufix + r.sum_all,
            l.sum_all    + r.sum_all
        }),
        .best_infix = std::max({
            l.best_infix,
            l.best_sufix + r.best_prefix,
            r.best_infix
        }),
        .sum_all = r.sum_all + l.sum_all
    };
}
node leaf(ll x) {
    return node{
        .best_prefix = std::max(x, 0ll),
        .best_sufix  = std::max(x, 0ll),
        .best_infix  = std::max(x, 0ll),
        .sum_all     = x
    };
}
node neutral() {
    return node{
        .best_prefix = 0,
        .best_sufix  = 0,
        .best_infix  = 0,
        .sum_all     = 0
    };
}

node T[2 * stb_n];
void update(int p, ll x) {
    p += stb_n; T[p] = leaf(x);
    while (p /= 2) T[p] = merge(T[2*p], T[2*p+1]);
}
ll query(int b, int e) {
    b += stb_n; e += stb_n;
    node L = neutral(), R = neutral(); while (b < e) {
        if (b & 1) L = merge(L, T[b++]);
        if (e & 1) R = merge(T[--e], R);
        b /= 2; e /= 2;
    }
    return merge(L, R).best_infix;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; for (int i = 0; i < n; i++) {
        ll x; std::cin >> x; update(i, x);
    }
    while (q--) {
        int b, e; std::cin >> b >> e; b--;
        std::cout << query(b, e) << '\n';
    }
}
