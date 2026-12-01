#include <bits/stdc++.h>
using ull = unsigned long long;
constexpr ull max_n = 200'000;
constexpr ull max_k = 1'000'000;
ull per_mod[max_k];
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    ull n, k; std::cin >> n >> k; 
    ull ans = 0; for (ull i = 0; i < n; i++) {
        ull x; std::cin >> x; ull mod = x % k;
        ull other = (k - mod) % k;
        ans += per_mod[other];
        per_mod[mod]++;
    }
    std::cout << ans;
}