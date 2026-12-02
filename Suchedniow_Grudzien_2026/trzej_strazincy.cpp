#include <bits/stdc++.h>
using ll = long long;
constexpr int max_n = 100000;
constexpr int log_n = 1 << 17;

ll A[2 * log_n];
ll B[2 * log_n];
ll C[2 * log_n];

void update(ll* T, int p, ll v) {
    p += log_n; ll diff = v - T[p];
    while (p) {T[p] += diff; p /= 2;}
}
ll query(ll* T, int b, int e) {
    b += log_n; e += log_n;
    ll ans = 0; while (b < e) {
        if (b & 1) ans += T[b++];
        if (e & 1) ans += T[--e];
        b /= 2; e /= 2;
    }
    return ans;
}
void load(ll* T, int n) {
    for (int i = 1; i <= n; i++) {
        ll v; std::cin >> v; update(T, i, v);
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q; 
    load(A, n); load(B, n); load(C, n);

    /*
    std::cout << query(A, 1, 1 + n) << '\n';
    std::cout << query(B, 1, 1 + n) << '\n';
    std::cout << query(C, 1, 1 + n) << '\n';
    std::cout << "STOP\n";
    */

    while (q--) {
        int t; std::cin >> t;
        ll* T; switch (t) {
        case 1: T = A; break;
        case 2: T = B; break;
        case 3: T = C; break;
        }
        int p; ll v; std::cin >> p >> v;
        update(T, p, v);
        
        // Zamiast tego nalezy szukac prefiksu, srodka i sufiksu
        ll ans = 0;
        for (int p = 0; p < n; p++) {           // dlugosc prefiksu 
            for (int s = 0; s < n; s++) {       // dlugosc sufiksu
                int c = n - p - s;              // dlugosc srodka
                if (c <= 0) continue;
                ll a1 = query(A,    1,         1 + p);
                ll a2 = query(B,    1 + p,     1 + p + c);
                ll a3 = query(C,    1 + p + c, n + 1);
                ans = std::max(ans, a1 + a2 + a3);
            }
        }

        std::cout << ans << '\n';
    }
}
