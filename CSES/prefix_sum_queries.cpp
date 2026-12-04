#include <bits/stdc++.h>
using ll = long long;
constexpr int stb_n = 1 << 18;

struct node {
    ll sum_all;
    ll best_prefix;
};
node T[2 * stb_n];
node merge(node a, node b) {
    return (node){
        .sum_all     = a.sum_all + b.sum_all,
        .best_prefix = std::max(
            a.best_prefix, 
            a.sum_all + b.best_prefix
        ) 
    };
}
void update(int p, ll val) {
    p += stb_n; T[p] = {val, std::max(0ll, val)};
    while (p /= 2) T[p] = merge(T[p*2], T[p*2+1]);
}
ll query(int b, int e) {
    b += stb_n; e += stb_n;
    node L = {0, 0}, R = {0,0 }; while (b < e) {
        if (b & 1) L = merge(L, T[b++]);
        if (e & 1) R = merge(T[--e], R);
        b /= 2; e /= 2;
    }
    return merge(L, R).best_prefix;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; for (int i = 1; i <= n; i++) {
        ll x; std::cin >> x; update(i, x);
    }
    while (q--) {
        ll t, x0, x1; std::cin >> t >> x0 >> x1;
        if (t == 1) update(x0, x1);
        else std::cout << query(x0, x1 + 1) << '\n';
    }
}
