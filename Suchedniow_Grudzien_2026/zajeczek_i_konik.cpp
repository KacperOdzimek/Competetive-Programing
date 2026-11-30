#include <bits/stdc++.h>
using ull = unsigned long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    ull a, b; std::cin >> a >> b;
    std::cout << ((a * b) / std::gcd(a, b));
}