#include <bits/stdc++.h>
using ll = long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; ll W; std::cin >> n >> W; std::multiset<ll> V;
    for (int i = 0; i < n; i++) {ll x; std::cin >> x; V.insert(x);}
    ll ans = 0; while (!V.empty()) {
        ll smallest = *V.begin();
        if (smallest >= W) break;
        ll missing = W - smallest;
        auto itr = V.lower_bound(missing);
        if (itr == V.end()) goto _cont;
        if (itr == V.begin()) itr++;
        if (itr == V.end()) goto _cont;
        if (*itr > missing) goto _cont;
        ans++; V.erase(itr);
    _cont:
        V.erase(V.begin());
    }
    std::cout << (ans ? "TAK" : "NIE") << '\n';
    std::cout << ans;
}