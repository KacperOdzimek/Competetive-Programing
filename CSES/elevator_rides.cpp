#include <bits/stdc++.h>
constexpr int max_n = 20;
constexpr int max_m = 1 << max_n; // Masks

int n, x;
int W[max_n];
std::pair<int, int> DP[max_m];  // Best solution where marked bit-persons where transported; Pair {rides, used weight}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n >> x; for (int i = 0; i < n; i++) std::cin >> W[i];
    int masks = 1 << n;

    for (int m = 1; m < masks; m++) {
        DP[m] = {INT_MAX / 2, INT_MAX / 2};
    }

    for (int m = 0; m < masks; m++) {
        auto dp = DP[m];
        for (int i = 0; i < n; i++) {
            if (m & (1 << i)) continue; // Person already transported

            int  nm  = m | (1 << i);
            auto ndp = dp;

            if (ndp.second + W[i] > x) {
                ndp.first++;        // Transport cached
                ndp.second = W[i];  // Cache person
            }
            else {
                ndp.second += W[i]; // Cache add person
            }

            DP[nm] = std::min(DP[nm], ndp);
        }
    }

    std::pair<int, int> ans = DP[masks - 1];
    if (ans.second) ans.first++;
    std::cout << ans.first;
}