#include <bits/stdc++.h>
constexpr int log_n = 1 << 18;
int T[2 * log_n];
void set(int p, int v) {
    p += log_n; T[p] = v; while (p > 1) {
        p /= 2; T[p] = std::min(T[2 * p], T[2 * p + 1]);
    }
}
int rmin(int b, int e) {
    b += log_n; e += log_n;
    if (b == e) return T[b];
    int ans = INT32_MAX; while (b < e) {
        if (b & 1) ans = std::min(ans, T[b++]);
        if (e & 1) ans = std::min(ans, T[--e]);
        b /= 2; e /= 2;
    }
    return ans;
}
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; 
    for (int i = 0; i < n; i++) {
        int x; std::cin >> x; set(i, x);
    }
    while (q--) {
        int b, e; std::cin >> b >> e; b--; 
        std::cout << rmin(b, e) << '\n';
    }
}
