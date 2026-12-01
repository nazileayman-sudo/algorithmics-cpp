#include "nearest_insertion.h"
#include "data_loader.h"
#include "plot_tour.h"

#include <iostream>
#include <string>
#include <map>
#include <list>
#include <climits>
#include <utility>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

/*pair<vector<int>, int> heuristic_nearest_insertion(
    const vector<vector<int>>& distance_matrix
) {
    /*
     * Return: A pair containing the optimized tour and the total cost.
     */
/*
    vector<int> tour;
    int total_cost = 0;

    list<int> sub_tour; // Usamos una lista para el sub_tour para poder insertar por ambos lados (i, j)
    map<int, bool> visited;
    int min = INT_MAX;
    int min_indice = 0;

    sub_tour.push_back(0); // Establecemos el nodo inicial aquí (se puede reemplazar con
    sub_tour.push_back(21); // un buclecito que itera 3 veces, comprueba visited y hace
    sub_tour.push_back(48); // rand()%distance_matrix.size())

    // Itero para que los nodos iniciales sean visitados y sumar los costes iniciales
    for (auto i = sub_tour.begin(); i != sub_tour.end(); ++i) {
      visited[*i] = true;
    }

    while (sub_tour.size() < distance_matrix.size()) {
        list<int>::iterator pos, nodo_i, nodo_j;

        for (auto i = sub_tour.begin(); i != sub_tour.end(); ++i) {

            for (int j = 0; j < distance_matrix[*i].size(); j++) {
//                cout << j << ": " << visited[j] << " | " << !visited[j] << endl; // Esto imprime la lista de los visitados. Borrar antes de entregar.
                // al no resetear el min, esto encontrará el min de todos los nodos del sub_tour
                if (distance_matrix[*i][j] < min and !visited[j]) {
                    min = distance_matrix[*i][j];
                    min_indice = j;
                    nodo_j = i;
                }
            }

        }


        // Localizar punto donde insertar Nodo
        pos = nodo_j;
        for (auto i = sub_tour.begin(); i != sub_tour.end(); ++i) {
            int dist_ik = distance_matrix[*i][*pos];
            int dist_ij = distance_matrix[*i][*nodo_j];
            int dist_jk = distance_matrix[*nodo_j][*pos];

            if ((dist_ik+dist_jk-dist_ij) < min) {
                pos = i;
            }

        }


        visited[min_indice] = true;
        min = INT_MAX;

    }
*/
    /*
    Escogemos 3 nodos aleatorios para el subtour
    Iteramos por todos los nodos cada nodo del subtour (for{for{]}) para encontrar los minimos.
    Identificar que dos nodos son los mas cercanos al nodo y meterlo en medio suyo
    En cuanto el subtour sea == nº nodos. Hemos terminado.
     */



    //tour = {begin(sub_tour), end(sub_tour)}; // Convertimos el subtour final en el vector tour pedido.
/*
    for (int i = 0; i < distance_matrix.size(); i++) {
        tour.push_back(sub_tour.front());
        sub_tour.pop_front();
        total_cost += distance_matrix[tour[i]][sub_tour.front()];
    }



    return {tour, total_cost};

}
*/

pair<vector<int>, int> heuristic_nearest_insertion(const vector<vector<int>>& distance_matrix)
{
    /*
     * Return: A pair containing the optimized tour and the total cost.
     */
    int n = distance_matrix.size();
    vector<int> tour;
    int total_cost = 0;

    // Solo ejecutamos la heurística si hay al menos una ciudad
    if (n > 0) {
        // SI hay 3 ciudades o menos no hace falta aplicar la heurística
        if (n <= 3) {
            for (int i = 0; i < n; ++i) {
                tour.push_back(i);
            }
        }
        else {
            vector<bool> visited(n, false);

            // PASO 1: Generamos el sub-tour inicial (3 ciudades aleatorias)
            for (int i = 0; i < 3; ++i) {
                int random_city;
                do {
                    random_city = rand() % n;
                } while (visited[random_city]); // Si la ciudad ya ha sido visitada, escogemos otra

                tour.push_back(random_city);
                visited[random_city] = true;
            }

            // PASO 2: Bucle greedy
            while (tour.size() < n) {
                int best_k = -1;
                int min_dist_to_tour = INT_MAX;

                // seleccionamos la ciudad
                for (int k = 0; k < n; ++k) {
                    if (!visited[k]) { // tan solo evaluamos ciudades no visitadas
                        int dist_k_to_tour = INT_MAX;

                        for (int c : tour) { // miramos su distancia con cada ciudad del sub-tour
                            if (distance_matrix[k][c] < dist_k_to_tour) {
                                dist_k_to_tour = distance_matrix[k][c]; // actualizamos la ciudad con menor distancia al sub-tour
                            }
                        }

                        if (dist_k_to_tour < min_dist_to_tour) { // escogemos la ciudad que minimiza al subtour
                            min_dist_to_tour = dist_k_to_tour;
                            best_k = k;
                        }
                    }
                }

                // Escogemos donde insertar la ciudad nueva en el sub-tour
                int best_pos = -1;
                int min_increment = INT_MAX;

                for (int p = 0; p < tour.size(); ++p) {
                    int i = tour[p];
                    int j = tour[(p + 1) % tour.size()];

                    int increment = distance_matrix[i][best_k] + distance_matrix[best_k][j] - distance_matrix[i][j]; //formula del incremento

                    if (increment < min_increment) {
                        min_increment = increment;
                        best_pos = p + 1;
                    }
                }

                // insertamos la ciudad al sub-tour en la mejor posición
                tour.insert(tour.begin() + best_pos, best_k);
                visited[best_k] = true;
            }
        }

        // PASO 3: Calculamos el coste del tour
        // Se ejecuta para cualquier caso en el que haya más de una ciudad
        if (tour.size() > 1) {
            for (int i = 0; i < tour.size(); ++i) { // recorremos las ciudades del tour
                total_cost += distance_matrix[tour[i]][tour[(i + 1) % tour.size()]];
            }
        }
    }

    return {tour, total_cost};
}

int main(int argc, char* argv[]) {
    // g++ nearest_insertion.cpp data_loader.cpp plot_tour.cpp -o nearest_insertion.bin -O3 && ./nearest_insertion.bin ./data/berlin52.tsp
    if (argc < 2) {
        cout << "Usage: " << argv[0] << " <path_to_tsp_file>" << endl;
        return 1;
    }

    srand(time(NULL)); // semilla del rand

    string file_path = argv[1];
    pair<vector<Node>, vector<int>> parsed_data = parse_tsplib_file(file_path);
    vector<Node> nodes = parsed_data.first;
    vector<int> optimal_tour = parsed_data.second;

    if (nodes.empty()) {
        cout << "No nodes loaded. Please check the file path and format." << endl;
        return 1;
    }

    vector<vector<int>> dist_matrix = build_distance_matrix(nodes);
    cout << "Successfully loaded " << dist_matrix.size() << " nodes." << endl;
    string instance_name = get_instance_name(file_path);

    if (!optimal_tour.empty()) {
        int optimal_cost = compute_tour_cost(optimal_tour, dist_matrix);
        cout << "Optimal Tour Cost from file: " << optimal_cost << endl;

        string optimal_png_path = instance_name + "_optimal_tour.png";
        if (export_tour_to_png(nodes, optimal_tour, optimal_png_path, "Optimal Tour", "#1f77b4")) {
            cout << "Saved optimal tour visualization to " << optimal_png_path << endl;
        } else {
            cout << "Could not write optimal tour PNG (requires gnuplot)." << endl;
        }
    } else {
        cout << "No optimal tour found in input file." << endl;
    }

    pair<vector<int>, int> insertion_result = heuristic_nearest_insertion(dist_matrix);
    cout << "Nearest Insertion Cost: " << insertion_result.second << endl;

    if (!insertion_result.first.empty()) {
        string computed_png_path = instance_name + "_nearest_insertion_tour.png";
        if (export_tour_to_png(nodes, insertion_result.first, computed_png_path, "Nearest Insertion Tour", "#d62728")) {
            cout << "Saved nearest-insertion tour visualization to " << computed_png_path << endl;
        } else {
            cout << "Could not write nearest-insertion tour PNG (requires gnuplot)." << endl;
        }
    } else {
        cout << "No computed nearest-insertion tour to visualize." << endl;
    }

    return 0;
}
