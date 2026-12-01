#include <iostream>
#include <climits>
#include <utility>

using namespace std;

pair<int, int> maxDyV(int **matriz, int n, int m) {
    pair<int, int> result;
    pair<int, int> izq, drch;

    if (n == 1 && m == 1) {
        result.first = matriz[0][0];
        result.second = INT_MIN;
        return result;
    }

    if (n > 1) {
        int n_1 = n / 2;
        int n_2 = (n % 2) ? n / 2 : n / 2 + 1;
        izq = maxDyV(matriz, n_1, m);
        drch = maxDyV(matriz + n_1, n_2, m);
    } else {
        int m_1 = m / 2;
        int m_2 = (m % 2) ? m / 2 : m / 2 + 1;
        izq = maxDyV(matriz, 1, m_1);
        drch = maxDyV(matriz, 1, m_2);
    }

    result.first = max(izq.first, drch.first);
    result.second = max(
        min(izq.first, drch.first),
        max(izq.second, drch.second)
    );
    return result;
}

int main() {
    int n = 3, m = 3;
    int **matriz = new int*[n];
    for (int i = 0; i < n; i++) {
        matriz[i] = new int[m];
    }

    matriz[0][0] = 5; matriz[0][1] = 3; matriz[0][2] = 8;
    matriz[1][0] = 2; matriz[1][1] = 9; matriz[1][2] = 1;
    matriz[2][0] = 7; matriz[2][1] = 4; matriz[2][2] = 6;

    pair<int, int> result = maxDyV(matriz, n, m);
    cout << "Max1: " << result.first << ", Max2: " << result.second << endl;

    return 0;
}
