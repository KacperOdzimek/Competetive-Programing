#include <bits/stdc++.h>
using ll = long long;
constexpr int max_n = 100000;
constexpr int base  = 1 << 17;
constexpr ll  min_inf = LONG_LONG_MIN / 2;

struct node {
    ll a, b, c; // Wszystko do tego
    ll ab, bc;  // Best prefiks-srodek, srodek-sufiks
    ll abc;     // Best odpowiedz
};

node T[2 * base];
node merge(node a, node b) {
    return {
        a.a + b.a,
        a.b + b.b,
        a.c + b.c,
        std::max({
            a.ab + b.b,
            a.a + b.ab
        }),
        std::max({
            a.bc + b.c,
            a.b + b.bc
        }),
        std::max({
            a.abc + b.c,
            a.ab + b.bc,
            a.a + b.abc
        })
    };
}
node leaf(ll a, ll b, ll c) {
    return {
        a, b, c,
        b,
        b,
        b
    };
}
void update(int pos) {
    pos += base; 
    while (pos /= 2) {
        T[pos] = merge(T[pos * 2], T[pos * 2 + 1]);
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; 
    for (int i = 0; i < n; i++) std::cin >> T[base + i].a;
    for (int i = 0; i < n; i++) std::cin >> T[base + i].b;
    for (int i = 0; i < n; i++) std::cin >> T[base + i].c;

    for (int i = 0; i < n; i++)    T[base + i] = leaf(
        T[base + i].a, T[base + i].b, T[base + i].c
    );

    for (int i = n; i < base; i++) T[base + i] = {
        0, 0, 0, min_inf, min_inf, min_inf
    };

    for (int i = base - 1; i >= 1; i--) {
        T[i] = merge(T[i * 2], T[i * 2 + 1]);
    }

    while (q--) {
        int t; std::cin >> t;
        int p; ll v; std::cin >> p >> v; p--;

        node& n = T[p + base];
        if (t == 1) {n.a = v; }
        if (t == 2) {n.b = v; }
        if (t == 3) {n.c = v; }
        n = leaf(n.a, n.b, n.c);
        update(p);

        std::cout << T[1].abc << '\n';
    }
}