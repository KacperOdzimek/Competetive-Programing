#include <bits/stdc++.h>
constexpr int max_nm = 500'000;
constexpr int log_nm = 1 << 20; // M deszczow, kazdy po 2 wartosci unikalne daje maks. milion y
using ll = long long;

int n, m; 
std::tuple<int, ll, ll> O[max_nm];
ll M = 0;   // Maksymalna

void load() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);

    std::vector<ll>             V;  // Wartosci x i y
    std::unordered_map<ll, int> RM; // Remap
    std::cin >> n >> m; for (int i = 0; i < m; i++) {
        int d; ll x, y; std::cin >> d >> x >> y;
        O[i] = {d, x, y}; V.push_back(x); V.push_back(y);
    }
    
    std::sort(V.begin(), V.end());
    ll cur_val = -1; int rm_val = -1; for (ll v : V) {
        if (cur_val == v) continue;
        cur_val = v; rm_val++;
        RM.insert({cur_val, rm_val});
    }

    for (int i = 0; i < m; i++) {
        auto [d, x, y] = O[i];
        x = RM[x]; y = RM[y];
        O[i] = {d, x, y};
        M = std::max({M, x, y});
    }

    std::sort(O, O + m, [](std::tuple<int, ll, ll> a, std::tuple<int, ll, ll> b){
        auto [ad, ax, ay] = a;
        auto [bd, bx, by] = b;
        if (ad != bd) return ad > bd;
        if (ax != bx) return ax < bx;
        return ay < by;
    });
}

void range_zero(int b, int e);
void range_add(int b, int e, int v);
int  range_max();

std::vector<int> process() {
    std::vector<int> ANS;

    int cd      = n + 1; 
    int day_ans = 0; 
    int day_max = 0;        // Inc. pierwszy dzien bez deszczu
    
    for (int i = 0; i < m; i++) {
        auto [d, x, y] = O[i];
        while (cd != d) {  // Zaakceptuj rozwiazanie dnia gdy ten sie konczy
            range_zero(day_max, M + 1);                 // W tym zakresie nie padalo
            if (cd <= n) ANS.push_back(range_max());    // Dodaj odpowiedz dnia
            day_max = 0; cd--;                          // Przejdz do nastepnego dnia
        }

        range_zero(day_max, x);     // Wyzeruj obszar bez deszczu       [day_max, x)
        range_add(x, y, 1);         // Dodaj dzien deszczu na zakresie  [x, y)
        day_max = std::max(day_max, (int)y);    // Zaznacz obszar z deszczem
    }

    range_zero(day_max, M + 1);
    ANS.push_back(range_max()); cd--;
    while (cd != 0) {
        ANS.push_back(0); cd--;
    }

    std::reverse(ANS.begin(), ANS.end());
    return ANS;
}

int main() {
    load(); auto ANS = process();
    for (int a : ANS) std::cout << a << '\n';
}

// DRZEWO PRZEDZIALOWE

int  T[2 * log_nm];
int  L[2 * log_nm];
bool Z[2 * log_nm];

// Dodaj na obu drzewach, tree i lazy
void apply_add(int p, int v) {
    T[p] += v; L[p] += v;
}

// Wyzeruj poddrzewo, zapamietaj w lazy
void apply_zero(int p) {
    T[p] = 0; L[p] = 0; Z[p] = true;
}

// Zepchnij lazy do dzieci (najpierw zero, potem add)
void push(int p) {
    if (Z[p]) {
        apply_zero(p * 2);
        apply_zero(p * 2 + 1);
        Z[p] = false;
    }
    if (L[p]) {
        apply_add(p * 2, L[p]);
        apply_add(p * 2 + 1, L[p]);
        L[p] = 0;
    }
}

// [b, e]   - niezmienny zakres zapytania
// v        - wartosc
// p        - obecny wierzcholek
// [l, r]   - przedzial wierzcholka
void range_add(int b, int e, int v, int p, int l, int r) {
    if (e <= l || r <= b) return;
    if (b <= l && r <= e) {
        apply_add(p, v);
        return;
    }

    push(p);
    int m = (l + r) / 2;

    range_add(b, e, v, p * 2, l, m);
    range_add(b, e, v, p * 2 + 1, m, r);

    T[p] = std::max(T[p * 2], T[p * 2 + 1]);
}

void range_zero(int b, int e, int p, int l, int r) {
    if (e <= l || r <= b) return;
    if (b <= l && r <= e) {
        apply_zero(p);
        return;
    }

    push(p);
    int m = (l + r) / 2;

    range_zero(b, e, p * 2, l, m);
    range_zero(b, e, p * 2 + 1, m, r);

    T[p] = std::max(T[p * 2], T[p * 2 + 1]);
}

// Max w wierzcholku zawsze
int range_max() {
    return T[1];
}

// Wrappery
void range_add(int b, int e, int v) {
    if (b >= e) return;
    range_add(b, e, v, 1, 0, log_nm);
}

void range_zero(int b, int e) {
    if (b >= e) return;
    range_zero(b, e, 1, 0, log_nm);
}
