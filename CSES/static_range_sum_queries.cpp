#include <bits/stdc++.h>
using ull = unsigned long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; std::vector<ull> V(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> V[i]; V[i] += V[i - 1];
    }
    while (q--) {
        int a, b; std::cin >> a >> b;
        std::cout << V[b] - V[a - 1] << '\n';
    }
}