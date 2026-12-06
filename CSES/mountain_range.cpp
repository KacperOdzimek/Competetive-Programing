// Pick highest
// Propagate DP+1 on reach range

#include <bits/stdc++.h>

constexpr int stb_n = 1 << 18;
int n; 

int DP[2 * stb_n]; // Max tree
int LZ[2 * stb_n]; // Lazy max
void apply_max(int p, int v) {
    DP[p] = std::max(DP[p], v);
    LZ[p] = std::max(LZ[p], v);
}
void push(int p) {
    apply_max(p*2,   LZ[p]);
    apply_max(p*2+1, LZ[p]);
    LZ[p] = 0;
}
void DP_max(int b, int e, int v, int l, int r, int p) {
    if (e <= l || b >= r) return;   // Ranges dont match
    if (b <= l && r <= e) {         // Ranges match exactly
        apply_max(p, v);
        return;
    }

    push(p);
    int m = (l + r) / 2;
    DP_max(b, e, v, l, m, 2*p);
    DP_max(b, e, v, m, r, 2*p+1);

    DP[p] = std::max(DP[p*2], DP[2*p+1]);
}
void DP_max(int b, int e, int v) {
    DP_max(b, e, v, 0, stb_n, 1);
}
int DP_query(int p) {
    p += stb_n; int ans = DP[p]; while (p /= 2) {
        ans = std::max({ans, LZ[p]});
    }
    return ans;
}

int MN[2 * stb_n]; // Mountain height max tree
void MN_set(int p, int v) {
    p += stb_n; do MN[p] = std::max(MN[p], v); while (p /= 2);
}
int MN_query(int b, int e) {
    b += stb_n; e += stb_n;
    int ans = 0; while (b < e) {
        if (b & 1) ans = std::max(ans, MN[b++]);
        if (e & 1) ans = std::max(ans, MN[--e]); 
        b /= 2; e /= 2;
    }
    return ans;
}

int left_furthest(int h, int i) {
    int lo = 0; int hi = i;
    int ans = i;
    while (lo < hi) {
        int m = (lo + hi) / 2;
        bool cond = MN_query(m, i) < h;
        if (cond) {
            ans = std::min(ans, m);
            hi = m;
        }
        else {
            lo = m + 1;
        }
    }
    return ans;
}

int right_furthest(int h, int i) {
    int lo = i + 1; int hi = n;
    int ans = i;
    while (lo < hi) {
        int m = (lo + hi) / 2;
        bool cond = MN_query(i + 1, m + 1) < h;
        if (cond) {
            ans = std::max(ans, m);
            lo = m + 1;
        }
        else {
            hi = m;
        }
    }
    return ans;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n; std::set<std::pair<int, int>> Q;
    for (int i = 0; i < n; i++) {
        int x; std::cin >> x; MN_set(i, x);
        Q.insert({x, i});
    }

    int ans = 0;
    while (Q.size()) {
        auto [h, i] = *(--Q.end()); // Highest [height, index]
        Q.erase(--Q.end());

        int dp = DP_query(i);
        ans = std::max(ans, dp);

        int lf = left_furthest(h, i);
        DP_max(lf, i, dp + 1);

        int rf = right_furthest(h, i);
        DP_max(i + 1, rf + 1, dp + 1);
    }

    std::cout << ans + 1;
}
