#include <bits/stdc++.h>
using ll = long long;

struct node { 
    ll sum, pref, suf, best;
};

constexpr int   log_n   = 1 << 18;
constexpr ll    neg_in  = -1'000'000'000'000'000'000LL; 
constexpr node  neutral = {0, neg_in, neg_in, neg_in};

node T[2 * log_n];
node merge(const node& a, const node& b) {
    return {
        a.sum + b.sum,
        std::max(a.pref, a.sum + b.pref),
        std::max(b.suf, b.sum + a.suf),
        std::max({a.best, b.best, a.suf + b.pref})
    };
}
void update(int p, ll x) {
    p += log_n; T[p] = {x, x, x, x};
    while (p /= 2) T[p] = merge(T[2 * p], T[2 * p + 1]);
}
ll query(int l, int r) { // [l, r)
    l += log_n; r += log_n;
    node L = neutral, R = neutral;
    while (l < r) {
        if (l & 1) L = merge(L, T[l++]);
        if (r & 1) R = merge(T[--r], R);
        l /= 2; r /= 2;
    }
    return merge(L, R).best;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q;

    for (int i = 0; i < 2 * log_n; i++) {
        T[i] = neutral;
    }

    for (int i = 0; i < n; i++) { 
        ll x; std::cin >> x; 
        T[log_n + i] = {x, x, x, x};
    }
    for (int i = log_n- 1; i >= 1; i--) {
        T[i] = merge(T[2 * i], T[2 * i + 1]);
    }

    while (q--) {
        int t; std::cin >> t;
        if (t == 1) {
            int p; ll x; std::cin >> p >> x;
            update(p - 1, x);
        } else {
            int b, e; std::cin >> b >> e;
            std::cout << query(b - 1, e) << '\n';
        }
    }
}
