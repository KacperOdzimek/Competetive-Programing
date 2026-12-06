#include <bits/stdc++.h>
using ll = long long;
constexpr int stb_n = 1 << 18;

int n, q;
ll TL[2 * stb_n];   // Rises +1 per positon  to left
ll TR[2 * stb_n];   // Rises +1 per position to right
void update(ll* T, int p, ll v, bool left) {
    ll dst = std::abs((left ? n - 1 : 0) - p);
    p += stb_n; T[p] = v + dst; while (p /= 2) {
        T[p] = std::min(T[2*p], T[2*p+1]);
    }
}
ll query(ll* T, int b, int e) {
    b += stb_n; e += stb_n;
    ll ans = LONG_LONG_MAX; while (b < e) {
        if (b & 1) ans = std::min(ans, T[b++]);
        if (e & 1) ans = std::min(ans, T[--e]);
        b /= 2; e /= 2;
    }
    return ans;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n >> q; for (int i = 0; i < n; i++) {
        ll x; std::cin >> x; 
        update(TL, i, x, true);
        update(TR, i, x, false);
    }
    for (int i = 0; i < q; i++) {
        int type; std::cin >> type;
        if (type == 1) {
            int p; ll x; std::cin >> p >> x; p--;
            update(TL, p, x, true); update(TR, p, x, false);
        }
        else {
            int p; std::cin >> p; p--;
            ll smallest_left  = query(TL, 0, p) - (n - p - 1);
            ll smallest_right = query(TR, p, n) - p;
            std::cout << std::min(smallest_left, smallest_right) << '\n';
        }
    }
}
