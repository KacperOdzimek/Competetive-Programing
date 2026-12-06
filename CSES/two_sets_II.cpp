#include <bits/stdc++.h> 
constexpr int mod = 1e9 + 7;

int main() { 
    std::cin.tie(0); std::ios::sync_with_stdio(0);
    int n; std::cin >> n;
    int sum = n * (n + 1) / 2;

    if (sum % 2 != 0) {
        std::cout << 0 << '\n';
        return 0;
    }

    int target = sum / 2;

    std::vector<int> dp(target + 1, 0); dp[0] = 1;
    for (int i = 1; i < n; i++) {
        for (int j = target; j >= i; j--) {
            dp[j] = (dp[j] + dp[j - i]) % mod;
        }
    }

    std::cout << dp[target] << '\n';
}
