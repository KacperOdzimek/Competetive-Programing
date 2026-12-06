#include <bits/stdc++.h>
using ull = unsigned long long;
constexpr int max_n = 2 * 100000;
constexpr int stb_n = 1 << 18;
constexpr ull mod   = 1'000'000'000 + 7;

int A[max_n];
ull DP[2 * stb_n];
void DP_add(int p, ull v) {
    p += stb_n; do (DP[p] += v) %= mod; while (p /= 2);
}
ull DP_query(int b, int e) {
    b += stb_n; e += stb_n;
    ull ans = 0; while (b < e) {
        if (b & 1) (ans += DP[b++]) %= mod;
        if (e & 1) (ans += DP[--e]) %= mod;
        b /= 2; e /= 2;
    }
    return ans;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; std::cin >> n; std::vector<std::pair<int, int>> V(n);
    for (int i = 0; i < n; i++) {
        int x; std::cin >> x; V[i] = {x, i};
    } std::sort(V.begin(), V.end());

    int sv = -1; int si = 0;
    for (int i = 0; i < n; i++) {
        auto [v, idx] = V[i];
        if (sv != v) {
            sv = v;
            si++;
        }
        A[idx] = si;
    }

    ull ans = 0; for (int i = 0; i < n; i++) {
        ull prefix = DP_query(0, A[i]);
        DP_add(A[i], prefix + 1);
        (ans += prefix + 1) %= mod;
    }

    std::cout << ans;
}
