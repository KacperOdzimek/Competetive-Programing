#include <bits/stdc++.h>
constexpr int max_n = 2 * 100000;
constexpr int stb_n = 1 << 18;

int T[2 * stb_n];
void update(int p, int s) {
    p += stb_n; T[p] += s;
    while (p /= 2) {
        int l = p * 2;
        int r = p * 2 + 1;
        T[p] = std::max(T[l], T[r]);
    }
}
int query_rec(int p, int val) {
    if (p >= stb_n) return p - stb_n;
    int l = p * 2; int r = p * 2 + 1;
    if (T[l] >= val) return query_rec(l, val);
    else return query_rec(r, val);
}
int query(int val) {
    if (T[1] < val) return 0;
    return query_rec(1, val);
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, m; std::cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int x; std::cin >> x; update(i, x);
    }
    while (m--) {
        int x; std::cin >> x;
        int p = query(x);
        if (p != 0) update(p, -x);
        std::cout << p << ' ';
    }
}
