#include <bits/stdc++.h>
constexpr int max_n = 2000;
constexpr int log_n = 1 << 11;
using ll = long long;

ll T[2 * log_n];
void set(int pos, ll v) {
    pos += log_n; 
    ll diff = v - T[pos];
    while (pos) {
        T[pos] += diff; pos /= 2;
    }
}
ll query(int beg, int end) {
    beg += log_n; end += log_n;
    ll ans = 0; while (beg < end) {
        if (beg & 1) ans += T[beg++];
        if (end & 1) ans += T[--end];
        beg /= 2; end /= 2;
    }
    return ans;
}

ll ALFA[max_n];
ll BETA[max_n];

void type1() {
    int i; ll a, b; std::cin >> i >> a >> b; i--;
    ALFA[i] = a; BETA[i] = b;
    set(i, ALFA[i] > BETA[i] ? 1 : 0);
}

void type2() {
    ll b, e; std::cin >> b >> e; b--; // dont e, inclusive
    std::cout << query(b, e) << '\n';
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, q; std::cin >> n >> q;
    for (int i = 0; i < n; i++) std::cin >> ALFA[i];
    for (int i = 0; i < n; i++) std::cin >> BETA[i];
    for (int i = 0; i < n; i++) set(i, ALFA[i] > BETA[i] ? 1 : 0);
    while (q--) {
        int t; std::cin >> t;
        if (t == 1) type1();
        if (t == 2) type2();
    }
}