//
//

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

void generar_grafo(int n, float probabilidad_arista, string nombre_fichero) {
    vector<pair<int, int>> aristas;

    // Generamos aristas aleatorias
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            // Genera un número del 0 al 99. Si es menor que la probabilidad, crea la arista
            if ((rand() % 100) < (probabilidad_arista * 100)) {
                aristas.push_back({i, j});
            }
        }
    }

    // Escribimos en el fichero
    ofstream archivo(nombre_fichero);
    archivo << n << " " << aristas.size() << endl;
    for (auto arista : aristas) {
        archivo << arista.first << " " << arista.second << endl;
    }
    archivo.close();
}

int main() {
    srand(time(NULL));

    // Generamos grafos de distintos tamaños con un 40% de probabilidad de conexión
    generar_grafo(10, 0.4, "data/grafo_10.txt");
    generar_grafo(12, 0.4, "data/grafo_12.txt");
    generar_grafo(15, 0.4, "data/grafo_15.txt");
    generar_grafo(18, 0.4, "data/grafo_18.txt");
    generar_grafo(20, 0.4, "data/grafo_20.txt");

    cout << "¡Grafos generados correctamente en la carpeta data/!" << endl;
    return 0;
}