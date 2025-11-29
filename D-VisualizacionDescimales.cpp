#include <bits/stdc++.h>
using namespace std;

// ====== Funciones originales ======
int cantidad_digitos(long long x) {
    if (x == 0) return 1;
    return floor(log10(x)) + 1;
}

long long orden_multiplicativo(long long q0) {
    long long base = 10 % q0;
    long long t = 1;
    while (base != 1) {
        base = (base * 10) % q0;
        t++;
    }
    return t;
}

int digitos(long long Ai, long long Aj) {
    long long g = gcd(Ai, Aj);

    long long p = Ai / g;
    long long q = Aj / g;

    int Do;
    if (p < q) {
        Do = 1;
    } else {
        long long entero = p / q;
        Do = floor(log10(entero)) + 1;
    }

    int a = 0;
    while (q % 2 == 0) q /= 2, a++;

    int b = 0;
    while (q % 5 == 0) q /= 5, b++;

    long long q0 = q;

    int L_no_per = max(a, b);

    int L_per = (q0 == 1 ? 0 : orden_multiplicativo(q0));

    return Do + L_no_per + L_per;
}
// =======================================

int main() {
    // EJEMPLO 1
    vector<long long> A1 = {1, 2, 3};
    int N1 = A1.size();
    long long suma1 = 0;

    for (int i = 0; i < N1; i++)
        for (int j = 0; j < N1; j++)
            suma1 += digitos(A1[i], A1[j]);

    cout << "Ejemplo 1: A = {1, 2, 3}\n";
    cout << "Esperanza = " << suma1 << " / " << (N1 * N1) << "\n\n";

    // EJEMPLO 2
    vector<long long> A2 = {2, 4, 5, 10};
    int N2 = A2.size();
    long long suma2 = 0;

    for (int i = 0; i < N2; i++)
        for (int j = 0; j < N2; j++)
            suma2 += digitos(A2[i], A2[j]);

    cout << "Ejemplo 2: A = {2, 4, 5, 10}\n";
    cout << "Esperanza = " << suma2 << " / " << (N2 * N2) << "\n\n";

    // EJEMPLO 3
    vector<long long> A3 = {7, 11};
    int N3 = A3.size();
    long long suma3 = 0;

    for (int i = 0; i < N3; i++)
        for (int j = 0; j < N3; j++)
            suma3 += digitos(A3[i], A3[j]);

    cout << "Ejemplo 3: A = {7, 11}\n";
    cout << "Esperanza = " << suma3 << " / " << (N3 * N3) << "\n\n";

    return 0;
}
