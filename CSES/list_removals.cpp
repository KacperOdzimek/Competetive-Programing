#include <bits/stdc++.h>
constexpr int stb_n = 1 << 18;

int A[stb_n];
int T[2 * stb_n];
void update(int p, int v) {
    p += stb_n; int diff = v - T[p];
    do T[p] += diff; while (p /= 2);
}
int query(int p, int c) {
    if (p >= stb_n) return p - stb_n;
    int l = 2 * p; int r = l + 1;
    if (T[l] >= c) return query(l, c);
    else return query(r, c - T[l]);
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; std::cin >> n; for (int i = 1; i <= n; i++) {
        std::cin >> A[i]; update(i, 1);
    }
    for (int i = 0; i < n; i++) {
        int p; std::cin >> p; p = query(1, p);
        update(p, 0); std::cout << A[p] << ' ';
    }
}
