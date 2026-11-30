#include <bits/stdc++.h>
using ull = unsigned long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    ull k; std::cin >> k; ull np = 0, p = 0; bool np_now = true;
    while (k != 0) {
        ull d = k % 10; k /= 10;
        if (np_now) np += d;
        else        p  += d;
        np_now = !np_now;
    }
    std::cout << (np == p ? "TAK\n" : "NIE\n"); 
}