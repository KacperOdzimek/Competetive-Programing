#include <bits/stdc++.h>
constexpr int max_n = 100'000 + 5;

int A[max_n];                               // Aktywne krawedzie
std::vector<std::pair<int, bool>> G[max_n]; // Cel krwawedzi, aktywnosc krawedzi

std::vector<std::vector<int>> ANS;
struct frame {
    int vertex;
    int parent;
    int index;
};
int P[max_n];           // Iterator po dzieciach
std::bitset<max_n> O;   // Czy na stacku?

void deactivate(int v, int u) {
    auto itr = std::lower_bound(G[v].begin(), G[v].end(), std::pair<int, bool>{u, false});
    if (itr->second) A[v]--;
    itr->second = false;
}
void unroll(std::stack<frame>& S) {    // Zglos cykl
    int v0 = S.top().vertex;
    std::vector<int> ans; while (true) {
        auto [v, p, i] = S.top();
        S.pop(); O[v] = false;
        ans.push_back(v);
        if (p == v0) break; // Zatrzymaj na domknieciu cyklu
    }
    ans.push_back(v0); O[v0] = true;
    ANS.push_back(std::move(ans));
}
void dfs(int v) {
    std::stack<frame> S;
    S.push({v, v, 0}); O[v] = true;
    while (S.size()) {
        int x = S.top().vertex;
        if (P[x] != (int)G[x].size()) {
            int next = G[x][P[x]].first;
            if (!G[x][P[x]].second) { // Erased edge
                P[x]++;
                continue;
            }
            deactivate(x, next); 
            deactivate(next, x);
            P[x]++;
            S.push({next, x, 0});
            if (O[next]) {  // Cycle
                unroll(S);
                continue;
            }
            O[next] = true;
        }
        else {
            O[x] = false; S.pop();
        }
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, m; std::cin >> n >> m; 
    for (int i = 0; i < m; i++) {
        int v, u, s0, s1; std::cin >> v >> u >> s0 >> s1; v--; u--;
        int change = s0 != s1; if (!change) continue;
        G[v].push_back({u, true}); G[u].push_back({v, true});
        A[v]++; A[u]++;
    }

    for (int v = 0; v < n; v++) {
        std::sort(G[v].begin(), G[v].end());    // Enable binary search
    }

    for (int v = 0; v < n; v++) {
        if (A[v] % 2 == 0) continue;
        std::cout << "NIE\n";
        return 0;
    }

    for (int v = 0; v < n; v++) {
        while (A[v]) dfs(v);
    }

    std::cout << ANS.size() << '\n';
    for (auto& C : ANS) {
        std::cout << C.size() - 1 << ' ';
        for (int v : C) std::cout << v + 1 << ' ';
        std::cout << "\n";
    }
}
