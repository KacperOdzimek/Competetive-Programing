/*
    Zostawiamy wszystkie krawedzie poza obiektami pytan
    Po ostatnim pytaniu tylko one zostaja, wiec o ten graf pyta ostatnie pytanie
    Wiec pytamy
    Dodajemy krawedz
*/

#include <bits/stdc++.h>
constexpr int max_dim = 200'000 + 1;
std::pair<int, int> EA[max_dim];

int DSU[max_dim];
void init(int n) {
    for (int i = 0; i < n; i++) DSU[i] = -1;
}
int rep(int v) {
    if (DSU[v] < 0) return v;
    DSU[v] = rep(DSU[v]);
    return DSU[v];
}
void join(int ra, int rb) {
    ra = rep(ra); rb = rep(rb);
    if (ra == rb) return;
    if (DSU[ra] < DSU[rb]) std::swap(ra, rb);   // If ra is not bigger (more negative)
    DSU[ra] += DSU[rb];
    DSU[rb] = ra; 
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, m, q; std::cin >> n >> m >> q;

    // Ladujemy wszystkie krawedzie
    std::set<std::pair<int, int>> E;
    for (int i = 0; i < m; i++) {
        int v, u; std::cin >> v >> u; v--; u--;
        if (v > u) std::swap(v, u);
        E.insert({v, u}); EA[i] = {v, u};
    }

    // Ladujemy pytania, zostawiamy tylko krawedzie z poza pytan
    std::vector<std::tuple<int, int, int>> Q(q); 
    for (int i = 0; i < q; i++) {
        int k, v, u; std::cin >> k >> v >> u; k--; v--; u--; 
        if (v > u) std::swap(v, u);
        Q[i] = {k, v, u}; E.erase(EA[k]);
    }

    // Budujemy DSU
    init(n); std::vector<bool> A(q); 
    for (auto k : E) join(k.first, k.second);
    
    // Odpowiadamy na zapytania i dodajemy krawedzie
    for (int i = q - 1; i >= 0; i--) {  // Zapytania od tylu
        auto [k, v, u] = Q[i];
        int rep_v = rep(v); int rep_u = rep(u);
        A[i] = (rep_v == rep_u);
        join(EA[k].first, EA[k].second);
    }

    // Odpowiadamy
    for (int i = 0; i < q; i++) {
        std::cout << (A[i] ? "TAK\n": "NIE\n");
    }
}