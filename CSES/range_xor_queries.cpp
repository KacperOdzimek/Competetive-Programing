#include <bits/stdc++.h>
using ll = long long;
constexpr int log_n = 1 << 18;

ll T[2 * log_n];
void update(int p, ll v) {
    p += log_n; T[p] = v;
    while (p /= 2) T[p] = T[2*p]^T[2*p+1];
}
ll query(int b, int e) {
    b += log_n; e += log_n;
    ll ans = 0; while (b < e) {
        if (b & 1) ans ^= T[b++];
        if (e & 1) ans ^= T[--e];
        b /= 2; e /= 2;
    }
    return ans;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        ll x; std::cin >> x; update(i, x);
    }
    while (q--) {
        ll a, b; std::cin >> a >> b;
        std::cout << query(a, b + 1) << '\n';
    }
}