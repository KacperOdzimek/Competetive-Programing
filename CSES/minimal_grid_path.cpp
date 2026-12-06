#include <bits/stdc++.h>
constexpr int max_n = 3000;

char M[max_n][max_n];
bool V[max_n][max_n];

int main() {
    std::cin.tie(0); std::ios::sync_with_stdio(0);
    int n; std::cin >> n;

    for (int i = 0; i < n; i++) {
        std::string str; std::cin >> str;
        for (int j = 0; j < n; j++) M[i][j] = str[j];
    }

    
    std::vector<std::pair<int,int>> Q, nQ;
    Q.push_back({0, 0}); V[0][0] = true;
    std::string ans; ans += M[0][0];
    for (int d = 0; d < 2 * n - 2; d++) {
        char best = 'Z' + 1;
        for (auto [x, y] : Q) {
            if (x + 1 < n) best = std::min(best, M[x + 1][y]);
            if (y + 1 < n) best = std::min(best, M[x][y + 1]);
        }

        nQ.clear();
        for (auto [x, y] : Q) {
            if (x + 1 < n && M[x + 1][y] == best && !V[x + 1][y]) {
                V[x + 1][y] = true;
                nQ.push_back({x + 1, y});
            }

            if (y + 1 < n && M[x][y + 1] == best && !V[x][y + 1]) {
                V[x][y + 1] = true;
                nQ.push_back({x, y + 1});
            }
        }

        ans += best;
        Q.swap(nQ);
    }

    std::cout << ans << '\n';
}
