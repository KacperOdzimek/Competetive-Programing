#include <bits/stdc++.h>
constexpr int stb_n = 1 << 18;
int n, k, T[2*stb_n];

void update(int p, int v) { 
    p += stb_n; int d = v - T[p]; 
    do T[p] += d; while (p /= 2); 
}

int kth_index(int r) { 
    int v = 1, target = r + 1;
    while (v < stb_n) {
        if (T[2*v] >= target) {
            v = 2*v;
        }
        else { 
            target -= T[2*v]; 
            v = 2*v + 1; 
        }
    }
    return v - stb_n;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n >> k; for (int i = 0; i < n; i++) update(i, 1);
    int r = 0; while (T[1]) {
        r = (r + k) % T[1];
        int idx = kth_index(r);
        update(idx, 0); std::cout << idx + 1 << ' ';
    }
}