#include <bits/stdc++.h>

bool is_prime(int p) {
    int upper = std::sqrt(p) + 1;
    for (int i = 2; i <= upper; i++) {
        if (p % i == 0) return false;
    }
    return true;
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int t; std::cin >> t; while (t--) {
        int a; std::cin >> a;
        for (int v = a / 2; v > 0; v--) {
            int m = a - v;
            if (is_prime(v) && is_prime(m)) {
                std::cout << v << ' ' << m << '\n';
                break;
            }
        }
    }  
}