#include <bits/stdc++.h>
using ull = unsigned long long;
constexpr int max_n = 200'000 + 1;
ull P[max_n];
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; for (int i = 1; i <= n; i++) {
        ull x; std::cin >> x; P[i] = P[i - 1] + x;
    }
    while (q--) {
        int l, r; std::cin >> l >> r;
        std::cout << P[r] - P[l - 1] << '\n';
    }
}