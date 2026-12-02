#include <bits/stdc++.h>
constexpr int max_n = 1000;

int n, q;
int P[max_n][max_n];

int P_by(int i, int j) {
    if (i < 0 || j < 0) return 0;
    return P[i][j];
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n >> q; for (int i = 0; i < n; i++) {
        std::string str; std::cin >> str;
        for (int j = 0; j < n; j++) {
            P[i][j] += str[j] == '*';
            P[i][j] += P_by(i - 1, j);
            P[i][j] += P_by(i, j - 1);
            P[i][j] -= P_by(i - 1, j - 1);
        }
    }
    while (q--) {
        int i0, j0, i1, j1; std::cin >> i0 >> j0 >> i1 >> j1;
        i0--; j0--; i1--; j1--;
        int ans = P_by(i1, j1);
        ans -= P_by(i1, j0-1);
        ans -= P_by(i0 - 1, j1);
        ans += P_by(i0 - 1, j0 - 1);
        std::cout << ans << '\n';
    }
}
