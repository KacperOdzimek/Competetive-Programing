#include <bits/stdc++.h>
using ll = long long;
bool even(ll x) {
    return std::abs(x) % 2 == 0;
}
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    ll np = 0; ll p = 0; int n; std::cin >> n; while (n--) {
        ll x; std::cin >> x;
        if (even(x)) p += x;
        else np += x;
    }
    std::cout << p << ' ' << np << '\n';
    if (p == np) std::cout << "REMIS\n";
    else std::cout << (p > np ? "PARZYSTE" : "NIEPARZYSTE");
}