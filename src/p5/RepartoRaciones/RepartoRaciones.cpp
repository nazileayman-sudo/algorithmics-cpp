#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * @brief Determina el numero maximo de cajas para entregar una cantidad exacta de kg
 * @param M: cantidad exacta de kilogramos a entregar
 * @param s: vector con los pesos de cada tipo de caja (s[i])
 * @param n: vector con las cantidades disponibles de cada tipo (n[i])
 * @param resultado: vector solucion. resultado[i] representa las cajas elegidas del tipo i
 * @return numero maximo total de cajas utilizadas, o -1 si es imposible
 **/
int repartoRaciones(int M, const vector<int> &s, const vector<int> &n, vector<int> &resultado) {
    int T_tipos = s.size();

    // Matriz T[T_tipos, M+1]
    vector<vector<int>> T(T_tipos, vector<int>(M + 1, -1));

    // CASO BASE: Para conseguir 0 kg se necesitan siempre 0 cajas
    for (int i = 0; i < T_tipos; i++) {
        T[i][0] = 0;
    }

    // RELLENO DE LA TABLA
    for (int i = 0; i < T_tipos; i++) {
        for (int j = 1; j <= M; j++) {
            int max_valor = -1;

            // çcuantas cajas 'k' del tipo i coger
            // el peso restante tras usar cajas de tipo k trataremos de rellenarlo
            // con cajas del tipo anterior i-1
            for (int k = 0; k <= n[i]; k++) {
                if (j - k * s[i] >= 0) {
                    int v1;

                    if (i - 1 < 0) {
                        // Si es la primera fila (i=0), solo es valido si el peso restante j queda exactamente en 0
                        if (j - k * s[i] == 0) {
                            v1 = 0;
                        } else {
                            v1 = -1;
                        }
                    } else {
                        v1 = T[i - 1][j - k * s[i]];
                    }

                    // Si el subproblema era alcanzable
                    if (v1 != -1) {
                        max_valor = max(max_valor, v1 + k);
                    }
                }
            }
            T[i][j] = max_valor;
        }
    }

    // Almacenamos el resultado de la esquina inferior derecha
    int total_cajas = T[T_tipos - 1][M];

    // RECONSTRUCCIÓN DE LA SOLUCIÓN (si el problema tiene solución)
    if (total_cajas != -1) {
        resultado.assign(T_tipos, 0);
        int i = T_tipos - 1;
        int j = M;

        while (i >= 0 && j > 0) {
            bool decision_tomada = false;

            // El bucle se detiene si superamos las cajas disponibles o si ya hemos encontrado el óptimo
            for (int k = 0; k <= n[i] && !decision_tomada; ++k) {
                if (j - k * s[i] >= 0) {
                    int v1;

                    if (i - 1 < 0) {
                        if (j - k * s[i] == 0) {
                            v1 = 0;
                        } else {
                            v1 = -1;
                        }
                    } else {
                        v1 = T[i - 1][j - k * s[i]];
                    }

                    // Si esta decisión 'k' formó parte del camino óptimo
                    if (v1 != -1 && (v1 + k == T[i][j])) {
                        resultado[i] = k;         // Registramos el uso de k cajas
                        j = j - k * s[i];         // Actualizamos el peso restante
                        decision_tomada = true;
                    }
                }
            }
            i = i -1; // Pasamos a evaluar el tipo de caja anterior
        }
    }

    return total_cajas;
}


int main() {
    // M = 14 kg. Tipo 0: peso 3kg (disponibles 3). Tipo 1: peso 4kg (disponibles 2).
    int M = 14;
    vector<int> pesos = {3, 4};
    vector<int> disponibles = {3, 2};
    vector<int> solucion;

    int totalCajas = repartoRaciones(M, pesos, disponibles, solucion);

    if (totalCajas != -1) {
        cout << "Solucion encontrada. Total de cajas: " << totalCajas << endl;
        for (size_t i = 0; i < solucion.size(); i++) {
            cout << "Tipo " << i << " (Peso " << pesos[i] << " kg): " << solucion[i] << " cajas." << endl;
        }
    } else {
        cout << "No es posible entregar exactamente " << M << " kg con las cajas del almacen." << endl;
    }

    return 0;
}