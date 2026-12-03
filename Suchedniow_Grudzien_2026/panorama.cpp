// Zeskalowac dane wejsciowe
// Pushowac na drzewo przedzial-przedzial
// Sprowadzic przedzial-przedzial do dzieci
// Odskalowac dane wyjsciowe

#include <bits/stdc++.h>
constexpr int max_n = 100'000;

// Drzewo Przedzialowe
constexpr int stb_n = 1 << 18;
int T[2 * stb_n];

int point_query(int p) {
    int ans = 0; p += stb_n; while (p) {
        ans = std::max(ans, T[p]); p /= 2;
    } return ans;
}

void print(int cnt) {
    for (int i = 0; i < cnt; i++) std::cout << point_query(i) << ' ';
    std::cout << '\n' << std::flush;
}

void range_set_max(int b, int e, int v) {
    b += stb_n; e += stb_n; while (b < e) {
        if (b & 1) T[b++] = std::max(T[b], v);
        if (e & 1) T[e]   = std::max(T[--e], v);
        b /= 2; e /= 2;
    }
    // print(20);
}

// Zadanie

int n;
std::tuple<int, int, int>    B[max_n];
std::unordered_map<int, int> OS; // Oryginalne do zeskalowane
std::unordered_map<int, int> SO; // Zeskalowane do oryginalne

void load() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n; 
    
    std::vector<int> all;
    for (int i = 0; i < n; i++) {
        int l, r, h; std::cin >> l >> r >> h;
        B[i] = {l, r, h}; all.push_back(l); all.push_back(r);
    }

    std::sort(all.begin(), all.end());
    int crr = -1; int itr = -1; for (int v : all) {
        if (crr == v) continue;
        crr = v; itr++; 
        OS.insert({crr, itr});
        SO.insert({itr, crr});
    }

    for (int i = 0; i < n; i++) {
        auto [l, r, h] = B[i];
        B[i] = {OS[l], OS[r], h};
    }
}

int max_r = 0;
void process() {
    for (int i = 0; i < n; i++) {
        auto [l, r, h] = B[i];
        range_set_max(l, r, h);
        max_r = std::max(max_r, r + 1);
    }
}

void answer() {
    int val = 0;
    std::vector<std::pair<int, int>> A;
    for (int i = 0; i < max_r; i++) {
        int new_val = point_query(i);
        if (val == new_val) continue;
        val = new_val;
        A.push_back({i, val});
    }
    std::cout << A.size() << '\n';
    for (auto [i, v] : A) {
        std::cout << SO[i] << ' ' << v << '\n';
    }
}

int main() {
    load();
    process();
    answer();
}
