#include <bits/stdc++.h>
using ull = unsigned long long;

constexpr int max_n = 500'000 + 5;
constexpr ull mod   = 1'000'000'007;
constexpr ull prime = 911382;

ull P[max_n];   // prime^i
ull H[max_n];   // H[i] = hash of s[0..i-1], left to right
ull R[max_n];   // R[i] = hash of !s[n-1], !s[n-2], ..., !s[i] (negated, right to left)

int n;

void load() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::string s; std::cin >> n >> s;
    P[0] = 1;  for (int i = 1; i <= n; i++)     P[i] = P[i - 1]  * prime % mod;
    H[0] = 0;  for (int i = 0; i < n; i++)      H[i + 1] = (H[i] * prime + (s[i] == '1')) % mod;
    R[n] = 0;  for (int i = n - 1; i >= 0; i--) R[i] = (R[i + 1] * prime + (s[i] == '0')) % mod;
}

bool check_length(int s, int l) {
    return (H[s + 1] + R[s + l + 1] * P[l]) % mod == (R[s + 1] + H[s - l + 1] * P[l]) % mod;
}

// s is last index in left part
int count_per_center(int s) {
    int lo = 1, hi = std::min(s + 1, n - 1 - s);
    int ans = 0;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (check_length(s, m)) { ans = m; lo = m + 1; }
        else hi = m - 1;
    }
    return ans;
}

int main() {
    load(); ull answer = 0;
    for (int i = 0; i < n; i++) answer += count_per_center(i);
    std::cout << answer;
}

/*
ŚLICZNE ARCHIWALNE ROZWIAZANIE Z PODWOJNYM HASZOWANIEM NA SEG TREE

// Config

#include <bits/stdc++.h>
using ull = unsigned long long;
constexpr int max_n = 500'000 + 5;
constexpr int stb_n = 1 << 19;

// Hash Config

constexpr ull h1_mod = 1'000'000'007;
constexpr ull h2_mod = 1'000'000'009;
constexpr ull prime  = 911382;
ull primes_h1[max_n];
ull primes_h2[max_n];

// Hash Operations

struct node {
    ull h1, h2; // Hash over loaded  sequence
    ull r1, r2; // Hash over negated sequence
    int length; // Segment length
};
node leaf(bool c) {
    ull v = c ? 1 : 0;
    ull n = c ? 0 : 1;
    return {v, v, n, n, 1};
}
node neutral() {
    return {0, 0, 0, 0, 0};
}
node merge(node l, node r) {
    return {
        (l.h1 * primes_h1[r.length] + r.h1) % h1_mod,
        (l.h2 * primes_h2[r.length] + r.h2) % h2_mod,
        (r.r1 * primes_h1[l.length] + l.r1) % h1_mod,
        (r.r2 * primes_h2[l.length] + l.r2) % h2_mod,
        l.length + r.length
    };
};
bool antisymetrical(node l, node r) {
    return l.h1 == r.r1 && l.h2 == r.r2;
}

// Hash segment tree

node T[2 * stb_n];
void pull(int p) {
    T[p] = merge(T[2*p], T[2*p+1]);
}
node query(int b, int e) {
    b += stb_n; e += stb_n;
    node L = neutral(), R = neutral(); while (b < e) {
        if (b & 1) L = merge(L, T[b++]);
        if (e & 1) R = merge(T[--e], R);
        b /= 2; e /= 2;
    }
    return merge(L, R);
}

// Logic

int n;

void load() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::string str; std::cin >> n >> str; 
    primes_h1[0] = primes_h2[0] = 1;
    for (int i = 1; i <= n; i++) {
        primes_h1[i] = primes_h1[i - 1] * prime % h1_mod;
        primes_h2[i] = primes_h2[i - 1] * prime % h2_mod;
    }
    for (int i = 0; i < n; i++) T[stb_n + i] = leaf(str[i] == '1');
    for (int i = stb_n - 1; i >= 0; i--) pull(i);
}

bool check_length(ull s, ull l) {
    node to_left  = query(s - l + 1, s + 1);    // [s-m, s]     length m
    node to_right = query(s + 1, s + l + 1);    // [s+1, s+m+1] length m
    return antisymetrical(to_left, to_right);
}

// s is last index in left part
ull count_per_center(ull s) {
    ull lo = 1; ull hi = std::min(s + 1, n - 1 - s);
    ull ans = 0; while (lo <= hi) {
        ull m = (lo + hi) / 2;
        if (check_length(s, m)) {
            ans = std::max(ans, m);
            lo = m + 1;
        }
        else {
            hi = m - 1;
        }
    }
    return ans;
}

ull solve() {
    ull answer = 0;
    for (int i = 0; i < n; i++) {
        answer += count_per_center(i);
    }
    return answer;
}

int main() {
    load(); std::cout << solve();
}
*/
