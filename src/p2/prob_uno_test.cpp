//
// Created for testing prob_uno functions
//
#include<iostream>
#include<climits>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

/************************************************************************/
// Función para encontrar los dos valores máximos en una matriz.
// Parámetros:
//      const int * matriz - puntero a la matriz sobre la que se hace la busqueda.
//      int n - numero de filas de la matriz
//      int m - numero de columnas de la matriz
//      int & max1 - referencia a entero donde se almacena el maximo de la matriz
//      int & max2 - referencia a entero donde se almacena el segundo maximo de la matriz (estrictamente menor a max1)
// Devuelve: Void
// PRE: n > 0 && m > 0
// POST: las variables max1 y max2 seran modificadas, pasando a almacenar los maximos de la matriz
void maxForce(int *matriz, int n, int m, int &max1, int &max2) {
    max1 = INT_MIN;
    max2 = INT_MIN;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matriz[i * m + j] > max1) {
                max2 = max1;
                max1 = matriz[i * m + j];
            } else if (matriz[i * m + j] > max2 && matriz[i * m + j] < max1) {
                max2 = matriz[i * m + j];
            }
        }
    }
}

/************************************************************************/
// Función para encontrar los dos valores máximos en una matriz.
// Parámetros:
//      const int * matriz - puntero a la matriz sobre la que se hace la busqueda.
//      int n - numero de filas de la matriz
//      int m - numero de columnas de la matriz
//      int & max1 - referencia a entero donde se almacena el maximo de la matriz
//      int & max2 - referencia a entero donde se almacena el segundo maximo de la matriz (estrictamente menor a max1)
//      int inicio - desplazamiento del comienzo de la matriz (0 por defecto)
// Devuelve: Void
// PRE: n > 0 && m > 0, inicio >= 0 && inicio < n*m
// POST: las variables max1 y max2 seran modificadas, pasando a almacenar los maximos de la matriz
void maxDyV(const int *matriz, int n, int m, int &max1, int &max2, int inicio = 0) {
    if (n == 1 && m == 1) {
        max1 = matriz[inicio];
        max2 = INT_MIN;
        return;
    }

    int max1_izq, max2_izq, max1_drch, max2_drch;

    if (n > 1) {
        int n_1 = n / 2;
        int n_2 = n - n_1;
        maxDyV(matriz, n_1, m, max1_izq, max2_izq, inicio);
        maxDyV(matriz, n_2, m, max1_drch, max2_drch, inicio + n_1 * m);
    } else {
        int m_1 = m / 2;
        int m_2 = m - m_1;
        maxDyV(matriz, 1, m_1, max1_izq, max2_izq, inicio);
        maxDyV(matriz, 1, m_2, max1_drch, max2_drch, inicio + m_1);
    }

    max1 = max(max1_izq, max1_drch);

    if (max1_izq != max1_drch) {
        max2 = max(max(max2_izq, max2_drch), min(max1_izq, max1_drch));
    }
    else {
        max2 = max(max2_izq, max2_drch);
    }
}

void mostrarMatriz(int *matriz, int n, int m) {
    for (int i = 0; i < n; i++) {
        cout << "[";
        for (int j = 0; j < m; j++) {
            cout << matriz[i * m + j];
            if (j < m - 1) cout << ", ";
        }
        cout << "]" << endl;
    }
}

int main(int argc, char *argv[]) {
    int n, m;
    
    cout << "Filas: ";
    cin >> n;
    cout << "Columnas: ";
    cin >> m;

    int *matriz = new int[n * m];

    cout << "Elementos aleatorios (0-99):" << endl;
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            matriz[i * m + j] = rand() % 100;
        }
    }
    
    cout << endl;
    mostrarMatriz(matriz, n, m);
    cout << endl;

    int max1, max2;

    cout << "Version Fuerza Bruta: " << endl;
    maxForce(matriz, n, m, max1, max2);
    cout << "Max1: " << max1 << ", Max2: " << max2 << endl;

    cout << "Version DyV: " << endl;
    maxDyV(matriz, n, m, max1, max2);
    cout << "Max1: " << max1 << ", Max2: " << max2 << endl;

    delete [] matriz;

    return 0;
}
