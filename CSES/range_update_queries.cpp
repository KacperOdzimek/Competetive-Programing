#include <bits/stdc++.h>
constexpr int log_n = 1 << 18;
using ll = long long;

ll T[2 * log_n];
ll query(int p) {
    ll ans = 0; p += log_n; while (p) {
        ans += T[p]; p /= 2;
    }
    return ans;
}
void update(int b, int e, ll v) {
    b += log_n; e += log_n;
    while (b < e) {
        if (b & 1) T[b++] += v;
        if (e & 1) T[--e] += v;
        b /= 2; e /= 2;
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        std::cin >> T[log_n + i];
    }
    while (q--) {
        int t; std::cin >> t;
        if (t == 1) {
            int b, e; ll v; std::cin >> b >> e >> v;
            update(b, e + 1, v);
        }
        else {
            int p; std::cin >> p;
            std::cout << query(p) << '\n';
        }
    }
}
