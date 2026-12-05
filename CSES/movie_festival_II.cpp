#include <bits/stdc++.h>
int main() {
    std::cin.tie(0); std::ios::sync_with_stdio(0); 
    int n, k; std::cin >> n >> k;

    std::vector<std::pair<int, int>> movies(n);
    for (int i = 0; i < n; i++) std::cin >> movies[i].first >> movies[i].second;
    sort(movies.begin(), movies.end(), [](auto a, auto b) {
        return a.second < b.second;
    });

    std::multiset<int> available;
    for (int i = 0; i < k; i++) available.insert(0);

    int ans = 0;
    for (auto [start, finish] : movies) {
        auto it = available.upper_bound(start);
        if (it == available.begin()) continue;

        --it;

        available.erase(it);
        available.insert(finish);
        ans++;
    }

    std::cout << ans << '\n';
}
