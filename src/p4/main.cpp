#include "graph_coloring.h"

#include <iostream>
#include <chrono>
#include <string>
using namespace std;

/*
Instrucciones de compilación: g++ -std=c++17 main.cpp graph_coloring.cpp -o graph_coloring
*/

// Función para imprimir la estructura del grafo pq así se comprueba mejor la solución.
void print_graph_structure(const Graph& graph) {
    cout << "\n=== Estructura del Grafo (Lista de Adyacencia) ===" << endl;
    for (int i = 0; i < graph.num_vertices; ++i) {
        cout << "  Vértice " << i << " -> adyacente a: [";
        if (graph.adj[i].empty()) {
            cout << "sin conexiones";
        } else {
            for (size_t j = 0; j < graph.adj[i].size(); ++j) {
                cout << graph.adj[i][j];
                if (j < graph.adj[i].size() - 1) {
                    cout << ", ";
                }
            }
        }
        cout << "]" << endl;
    }
    cout << "==================================================\n" << endl;
}

/**
 * @brief Función principal que carga un grafo, realiza coloreo voraz y ejecuta algoritmos de backtracking y branch-and-bound.
 * @param argc Número de argumentos de línea de comandos.
 * @param argv Array de argumentos de línea de comandos (espera ruta de archivo de grafo y opcionalmente colores máximos).
 * @return 0 en éxito, 1 en error.
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: " << argv[0] << " <graph_file> [max_colors_for_backtracking]" << endl;
        cout << "Example: " << argv[0] << " data/map_coloring_example.txt 3" << endl;
        return 0;
    }

    string file_path = argv[1];
    Graph graph = parse_graph_file(file_path);

    if (graph.num_vertices <= 0) {
        cout << "Failed to load graph. Please check the file format." << endl;
        return 1;
    }

    int edge_count = 0;
    for (const auto& neighbors : graph.adj) {
        edge_count += static_cast<int>(neighbors.size());
    }
    edge_count /= 2;

    cout << "Loaded graph with " << graph.num_vertices << " vertices and " << edge_count << " edges." << endl;

    vector<int> greedy_colors = greedy_coloring(graph);
    int greedy_used = count_used_colors(greedy_colors);
    cout << "Greedy coloring uses " << greedy_used << " colors." << endl;

    if (argc >= 3) {
        int max_colors = stoi(argv[2]);
        ColoringResult backtracking_result = backtracking_color_with_k(graph, max_colors);
        print_coloring_solution(backtracking_result, "Backtracking with max K=" + to_string(max_colors));
    }

    ColoringResult bnb_result = branch_and_bound_min_colors(graph);
    print_coloring_solution(bnb_result, "Branch and Bound Optimal Coloring");

    return 0;
/*
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <graph_file> <max_colors_for_backtracking>" << endl;
        return -1;
    }

    string file_path = argv[1];
    Graph graph = parse_graph_file(file_path);

    if (graph.num_vertices <= 0) {
        return 1;
    }

    int max_colors = stoi(argv[2]);

    // --- MEDICIÓN BACKTRACKING ---
    chrono::high_resolution_clock::time_point t0_bt = chrono::high_resolution_clock::now();
    ColoringResult backtracking_result = backtracking_color_with_k(graph, max_colors);
    chrono::high_resolution_clock::time_point tf_bt = chrono::high_resolution_clock::now();
    chrono::duration<double> duracion_bt = chrono::duration_cast<chrono::duration<double>>(tf_bt - t0_bt);

    // --- MEDICIÓN BRANCH AND BOUND ---
    chrono::high_resolution_clock::time_point t0_bnb = chrono::high_resolution_clock::now();
    ColoringResult bnb_result = branch_and_bound_min_colors(graph);
    chrono::high_resolution_clock::time_point tf_bnb = chrono::high_resolution_clock::now();
    chrono::duration<double> duracion_bnb = chrono::duration_cast<chrono::duration<double>>(tf_bnb - t0_bnb);

    // Imprimimos la fila de datos para el .dat en este orden:
    // 1. Número de vértices (tamaño)
    // 2. Tiempo Backtracking | 3. Nodos Generados BT | 4. Nodos Podados BT
    // 5. Tiempo BnB          | 6. Nodos Generados BnB | 7. Nodos Podados BnB
    cout << graph.num_vertices << " "
         << duracion_bt.count() << " " << backtracking_result.nodes_generated << " " << backtracking_result.nodes_pruned << " "
         << duracion_bnb.count() << " " << bnb_result.nodes_generated << " " << bnb_result.nodes_pruned << endl;

    return 0;*/
}

