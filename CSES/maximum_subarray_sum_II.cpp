#include <bits/stdc++.h>
using ll = long long;
constexpr int stb_n = 1 << 18;

ll T[2 * stb_n];
void set(int p, ll v) {
    p += stb_n; T[p] = v;
    while (p /= 2) T[p] = std::max(T[2*p], T[2*p+1]);
}
ll query(int b, int e) {
    b += stb_n; e += stb_n;
    ll res = LONG_LONG_MIN / 4; while (b < e) {
        if (b & 1) res = std::max(res, T[b++]);
        if (e & 1) res = std::max(res, T[--e]);
        b /= 2; e /= 2;
    }
    return res;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, a, b; std::cin >> n >> a >> b; std::vector<ll> V(n);
    for (int i = 0; i < n; i++) std::cin >> V[i];
    ll pf = 0; for (int i = 1; i <= n; i++) {
        set(i, V[i - 1] + pf); pf += V[i - 1];
    }
    ll ans = LONG_LONG_MIN / 4;
    for (int i = 0; i + a <= n; i++) {
        ll beg = T[i + stb_n];
        ll end = query(
            std::min(i + a, n), 
            std::min(i + b + 1, n + 1)
        );
        ans = std::max(ans, end - beg);
    }
    std::cout << ans;
}
