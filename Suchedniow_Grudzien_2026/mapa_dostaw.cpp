#include <bits/stdc++.h>
using ull = unsigned long long;
constexpr int max_n = 2 * 100000 + 1;
std::vector<std::pair<int, ull>> G[max_n];
ull T[max_n];
 
int main() {
    int n, m; std::cin >> n >> m; while (m--) {
        int x0, x1, c; std::cin >> x0 >> x1 >> c; x0--; x1--;
        G[x0].push_back({x1, c}); G[x1].push_back({x0, c});
    }

    if (n == 1) {
        std::cout << 0;
        return 0;
    }
 
    // Time, City
    std::priority_queue<
        std::pair<ull, int>, 
        std::vector<std::pair<ull, int>>, 
        std::greater<std::pair<ull, int>>
    > Q; 
    
    Q.push({0, 0}); while (!Q.empty()) {
        auto [t, v] = Q.top(); Q.pop();
        if (T[v] != 0 && T[v] <= t) continue; 
        T[v] = t; for (auto [u, c] : G[v]) {
            ull at = t + c; Q.push({at, u});
        }
    }
 
    if (T[n - 1] == 0) std::cout << "-1";
    else std::cout << T[n - 1];
}

/*
4 5
1 2 5
2 4 4
1 3 1
3 4 15
2 3 2
*/