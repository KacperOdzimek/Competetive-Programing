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
            r.best_infix,
        }),
        .sum_all = r.sum_all + l.sum_all
    };
}

node T[2 * stb_n];
void update(int p, ll x) {
    p += stb_n; T[p] = {x, x, x, x};
    while (p /= 2) T[p] = merge(T[2*p], T[2*p+1]);
}
ll query() {
    return T[1].best_infix;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; for (int i = 0; i < n; i++) {
        ll x; std::cin >> x; update(i, x);
    }
    while (q--) {
        int p; ll x; std::cin >> p >> x; p--;
        update(p, x); std::cout << query() << '\n';
    }
}
