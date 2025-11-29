#include <iostream>
#include <vector>
using namespace std;

bool isValid(const vector<int>& v) {
    long long suma = v[0];
    int contador = 1;

    for (int i = 1; i < v.size(); i++) {
        contador++;
        suma += v[i];

        if (suma % contador != 0) {
            return false;
        }
    }
    return true;
}
void generar(int posicion, vector<int>& globos, int N, int K, int& total) {
    if (posicion == N) {
        if (isValid(globos)) {
            total++;
        }
        return;
    }

    for (int i = 1; i <= K; i++) {
        globos[posicion] = i;
        generar(posicion + 1, globos, N, K, total);
    }
}
int cont(int N, int K) {
    vector<int> globos(N);
    int total = 0;
    generar(0,globos,N,K,total);
    return total;
}

int main() {

    // ===============================
    // EJEMPLO 1: N=3, K=3 → OUTPUT: 5
    // ===============================
    cout << "Ejemplo 1 (N=3, K=3): ";
    cout << cont(3, 3) << endl;

    // ===============================
    // EJEMPLO 2: N=4, K=1 → OUTPUT: 1
    // ===============================
    cout << "Ejemplo 2 (N=4, K=1): ";
    cout << cont(4, 1) << endl;

    // ===============================
    // OTROS EJEMPLOS QUE PASASTE
    // ===============================
    cout << "Ejemplo 3 (N=2, K=0 NO EXISTE — ejemplo original era secuencias fijas)" << endl;

    // Para tus secuencias hechas a mano:
    vector<vector<int>> ejemplos = {
        {1,1,1},
        {1,3,2},
        {2,2,2},
        {3,1,2},
        {3,3,3}
    };

    for (auto& v : ejemplos) {
        cout << "[ ";
        for (int x : v) cout << x << " ";
        cout << "] → " << (isValid(v) ? "Y" : "N") << endl;
    }

    return 0;
}

