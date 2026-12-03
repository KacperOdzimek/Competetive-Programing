#include <bits/stdc++.h>

#ifndef LOCAL
#include "gaplib.h"
void MinMax(long long s, long long t, long long *mn, long long *mx);
#else

std::vector<long long> T = {1, 3, 5, 10};

long long findGap(int T, int N);
void MinMax(long long s, long long t, long long *mn, long long *mx) {
    *mn = -1; *mx = -1;
    
    for (int i = 0; i < T.size(); i++) {
        if (T[i] < s) continue;
        *mn = T[i]; break;
    }

    for (int i = T.size() - 1; i >= 0; i--) {
        if (T[i] > t) continue;
        *mx = T[i]; break;
    }
}

int main() {
    std::cout << findGap(2, T.size());
}

#endif

using ll = long long;
constexpr ll LIM = 1'000'000'000'000'000'000;

ll find_gap_1(int T, int N) {
    ll min = 0; ll max = LIM;
    std::vector<ll> P;

    while (min <= max) {
        if (P.size() >= N) break;
        ll mn, mx; MinMax(min, max, &mn, &mx);
        if (mn == -1 || mx == -1) break;
        P.push_back(mn); P.push_back(mx);
        min = mn + 1; max = mx - 1;
    }

    ll ans = 0; std::sort(P.begin(), P.end());
    for (int i = 1; i < P.size(); i++) {
        ans = std::max(ans, P[i] - P[i - 1]);
    }
    
    return ans;
}

ll find_gap_2(int, int N) {
    ll lo, hi; MinMax(0, LIM, &lo, &hi);   // N + 1 koszt

    ll D = hi - lo;
    ll C = (D + N - 2) / (N - 1);   // Sufit(D/(N-1)); Metoda szufladkowa

    ll ans = 0, last = lo;
    for (ll s = lo + 1; s <= hi; s += C) {      // Kubelki [s, s+C-1] - musza byc rozlaczne!!!
        ll t = std::min(hi, s + C - 1), mn, mx; // Nie przekrocz granicy
        MinMax(s, t, &mn, &mx);
        if (mn != -1) {
            ans = std::max(ans, mn - last); 
            last = mx;
        }
    }

    return ans;
}

long long findGap(int T, int N) {
    if (T == 1) return find_gap_1(T, N);    
    return find_gap_2(T, N);
}
