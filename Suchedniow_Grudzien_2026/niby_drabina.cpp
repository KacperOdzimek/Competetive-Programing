/*
    Zadanie:
    * Nalezy stwierdzic czy zasatany graf mozna przeksztalcic w drabine
    * Nalezy drabine odtworzyc
    
    Drabina:
    - Musi miec parzyscie wierzcholkow
    - Stopien kazdego wiezcholka  stopniu 3
    - Cztery wierzcholki o stopniu 1
*/

#include <bits/stdc++.h>
constexpr int max_n = 200'000;
std::vector<int> G[max_n];
int D[max_n];

int DEPTH[max_n];
int PREV[max_n];
void bfs(int v1) {
    // Wierzcholek, Dystnas
    std::queue<std::pair<int, int>> Q; 
    DEPTH[v1] = 1; PREV[v1] = v1;
    Q.push({v1, 1}); while (Q.size()) {
        auto [v, d] = Q.front(); Q.pop();
        for (int u : G[v]) {
            if (DEPTH[u] && DEPTH[u] <= d + 1) continue;
            DEPTH[u] = d + 1; PREV[u] = v;
            Q.push({u, d + 1});
        }
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, m; std::cin >> n >> m; 
    int v, u; for (int i = 0; i < m; i++) {
        std::cin >> v >> u; v--; u--;
        G[v].push_back(u); D[u]++;
        G[u].push_back(v); D[v]++;
    }

    std::set<int> D1; bool other_3 = true;
    for (int i = 0; i < n; i++) {
        if (D[i] == 1)      D1.insert(i);
        else if (D[i] != 3) other_3 = false;
    }

    if (D1.size() != 4 || other_3 == false) {
        std::cout << "NIE\n";
        return 0;
    }

    // WYZNACZANIE PIERWSZEJ OSI
    int v1 = *D1.begin(); bfs(v1);
    int v2 = -1; for (int v : D1) {
        if (v == v1) continue;
        if (DEPTH[v] == n / 2) {
            v2 = v; break;
        }
    }
    if (v2 == -1) {
        std::cout << "NIE\n";
        return 0;
    }
    std::vector<int> O1;
    while (true) {
        O1.push_back(v2);
        if (v2 == PREV[v2]) break;
        v2 = PREV[v2];
    }
    if (O1.size() < n / 2) {
        std::cout << "NIE\n";
        return 0;
    }

    // WYZNACZANIE DRUGIEJ OSI
    int v3 = -1; for (int v : D1) {
        if (v == O1.front() || v == O1.back()) continue;   // NOWE
        if (DEPTH[v] == 4) {
            v3 = v; break;
        }
    }
    if (v3 == -1) {
        std::cout << "NIE\n";
        return 0;
    }
    for (int i = 0; i < max_n; i++) {
        DEPTH[i] = 0; PREV[i] = 0;
    }
    bfs(v3);
    int v4 = -1; for (int v : D1) {
        if (v == O1.front() || v == O1.back()) continue;   // NOWE
        if (v == v3) continue;
        if (DEPTH[v] == n / 2) {
            v4 = v; break;
        }
    }
    if (v4 == -1) {
        std::cout << "NIE\n";
        return 0;
    }
    std::vector<int> O2;
    while (true) {
        O2.push_back(v4);
        if (v4 == PREV[v4]) break;
        v4 = PREV[v4];
    }
    if (O2.size() < n / 2) {
        std::cout << "NIE\n";
        return 0;
    }

    // OSIE MUSZA BYC ROZLACZNE
    {
        std::vector<char> used(n, 0);
        for (int x : O1) used[x] = 1;
        for (int x : O2) if (used[x]) {
            std::cout << "NIE\n";
            return 0;
        }
    }

    // SPRAWDZAMY POLACZENIA
    for (int i = 1; i < (n / 2) - 1; i++) {
        int u1 = O1[i]; int u2 = O2[i];
        auto& ADJJ = G[u1];
        if (std::find(ADJJ.begin(), ADJJ.end(), u2) == ADJJ.end()) {
            std::cout << "NIE\n";
            return 0;
        }
    }

    // WYPISUJEMY
    std::cout << "TAK\n";
    for (int i = n / 2 - 1; i >= 0; i--) {
        std::cout << O1[i] + 1 << ' ' << O2[i] + 1 << '\n';
    }
}

/*
10 11
4 8
4 6
7 2
9 7
2 1
5 4
6 3
6 10
10 8
7 8
2 10
*/

/*
10 10
4 8
4 6
7 2
9 7
2 1
5 4
6 3
6 10
7 8
2 10
*/