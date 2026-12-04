#include <bits/stdc++.h>
constexpr int max_n = 2 * 100000;
constexpr int max_q = 2 * 100000;
constexpr int max_d = max_n + 2 * max_q; // Distinct salaraies
constexpr int stb_d = 1 << 20; 

std::map<int, int> S; // Salaries Scale

int A[1 + max_n];
int T[2 * stb_d];   // Salary : Count
void add(int p, int d) {
    p += stb_d; do T[p] += d; while (p /= 2);
}
int query(int b, int e) {
    b += stb_d; e += stb_d;
    int ans = 0; while (b < e) {
        if (b & 1) ans += T[b++];
        if (e & 1) ans += T[--e];
        b /= 2; e /= 2; 
    }
    return ans;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; 

    std::vector<int> ALL;
    for (int i = 1; i <= n; i++) {
        std::cin >> A[i]; ALL.push_back(A[i]);
    }

    std::vector<std::tuple<char, int, int>> Q;
    while (q--) {
        char c; int x0, x1; std::cin >> c >> x0 >> x1;
        Q.push_back({c, x0, x1});
        if (c == '?') ALL.push_back(x0);
        ALL.push_back(x1);
    }

    std::sort(ALL.begin(), ALL.end());
    int crr = -1; int idx = -1; for (int s : ALL) {
        if (s == crr) continue;
        crr = s; idx++; S.insert({crr, idx});
    }

    for (int i = 1; i <= n; i++) {
        A[i] = S[A[i]];
        add(A[i], 1);
    }

    for (auto [c, x0, x1] : Q) {
        if (c == '!') {
            x1 = S[x1]; 
            add(A[x0], -1);
            A[x0] = x1;
            add(A[x0], 1);            
        }
        else if (c == '?') {
            x0 = S[x0]; x1 = S[x1];
            std::cout << query(x0, x1 + 1) << '\n';
        }
    }
}
