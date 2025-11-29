#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const long double EPS = 1e-15;

ll gcdll(ll a, ll b) {
    return b == 0 ? a : gcdll(b, a % b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll S, K;
    cin >> N >> S >> K;

    vector<ll> H(N), L(N), U(N);
    for (int i = 0; i < N; i++)
        cin >> H[i] >> L[i] >> U[i];

    // Intervalo permitido global para w (pago por hora)
    long double w_min_global = 0;
    long double w_max_global = 1e18;

    for (int i = 0; i < N; i++) {
        long double lo = (long double)L[i] / (long double)H[i];
        long double hi = (long double)U[i] / (long double)H[i];
        w_min_global = max(w_min_global, lo);
        w_max_global = min(w_max_global, hi);
    }

    if (w_min_global > w_max_global + EPS) {
        cout << "*\n";
        return 0;
    }

    auto factible = [&](long double w) {
        long double total = 0;
        for (int i = 0; i < N; i++) {
            long double wlo = (long double)L[i] / H[i];
            long double whi = (long double)U[i] / H[i];

            // si w no cabe en su rango, este cleaner no puede usarse
            if (w + EPS < wlo || w - EPS > whi) continue;

            ll max_calles = K / H[i];
            total += max_calles;
            if (total >= S) return true;
        }
        return total >= S;
    };

    // Búsqueda binaria sobre w
    long double lo = w_min_global;
    long double hi = w_max_global;

    for (int it = 0; it < 100; it++) {
        long double mid = (lo + hi) / 2;
        if (factible(mid))
            hi = mid;
        else
            lo = mid;
    }

    long double w = hi;

    // Queremos costo = w * S como fracción irreducible
    // reconstrucción racional aproximada: w ≈ a/b → (a*S)/b

    // Tomamos una aproximación fraccionaria:
    const long double LIM = 1e12;
    long double aprox = w;
    ll den = 1, num;

    // Escalamos hasta que sea entero o lleguemos al límite
    while (fabsl(aprox - floor(aprox + 0.5)) > 1e-12 && den < (ll)1e12) {
        den *= 10;
        aprox = w * den;
    }

    num = (ll) llround(aprox);

    // costo = (num * S) / den
    __int128 X = (__int128)num * S;
    ll Y = den;

    // reducir fracción X/Y
    ll g = gcdll((ll)llabs((long long)X), Y);
    X /= g;
    Y /= g;

    long long Xout = (long long)X;
    long long Yout = (long long)Y;

    cout << Xout << " " << Yout << "\n";
    return 0;
}
