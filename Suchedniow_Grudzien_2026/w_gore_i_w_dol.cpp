#include <bits/stdc++.h>
using ll = long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; std::cin >> n; std::vector<ll> V(n);
    for (int i = 0; i < n; i++) std::cin >> V[i];
    std::sort(V.begin(), V.end()); int upp = (n + 1) / 2;
    for (int i = 0; i < upp; i++) std::cout << V[i] << ' ';
    for (int i = n - 1; i >= upp; i--) std::cout << V[i] << ' ';
}