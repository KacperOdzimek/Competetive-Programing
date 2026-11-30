#include <bits/stdc++.h>
constexpr int max_n = 5001;
int DP[max_n][max_n]; // (i, j) iIle ruchow by zamienic prefiks slowa a i, w prefiks slowa b j
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::string a, b; std::cin >> a >> b;
    a = '?' + a; b = '?' + b;
    for (size_t i = 0; i < a.size(); i++) DP[i][0] = i; // Ma sens
    for (size_t i = 0; i < b.size(); i++) DP[0][i] = i; // Ma sens
    for (int i = 1; i < a.size(); i++) {
        for (int j = 1; j < b.size(); j++) {
            if (a[i] == b[j]) DP[i][j] = DP[i - 1][j - 1];  // Rozszerzamy oba prefiksy
            else DP[i][j] = std::min({
                DP[i - 1][j],       // Usuniecie
                DP[i - 1][j - 1],   // Zamiana
                DP[i][j - 1]        // Wstawienie
            }) + 1;
        }
    }
    std::cout << DP[a.size() - 1][b.size() - 1];
}