#include <bits/stdc++.h>
constexpr int stb_n = 1 << 18;

int T[2 * stb_n];
void update(int p, int v) {
    p += stb_n; T[p] += v; p /= 2;
    T[p] = (
        (T[2*p]   ? 1 : 0) +
        (T[2*p+1] ? 1 : 0)
    );
    while (p /= 2) T[p] = T[2*p] + T[2*p+1];
}
bool check(int k) {
    return T[1] <= k;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n, k; std::cin >> n >> k; std::vector<std::pair<int, int>> R(n);
    for (int i = 0; i < n; i++) {
        int x; std::cin >> x; R[i] = {x, i};
    } 
    
    std::sort(R.begin(), R.end());
    std::vector<int> V(n);
    int rv = -1; int ri = 0; for (int i = 0; i < n; i++) {
        auto [v, idx] = R[i];
        if (v != rv) {
            rv = v; ri++;
        }
        V[idx] = ri;
    }

    std::queue<int> Q; long long ans = 0;
    for (int i = 0; i < n; i++) {
        Q.push(V[i]); update(V[i], 1);
        while (!check(k)) {
            int v = Q.front(); Q.pop();
            update(v, -1); // removal
        }
        ans += Q.size();
    }
    
    std::cout << ans;
}
