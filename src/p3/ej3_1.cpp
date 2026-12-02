#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

vector<pair<int, int>> greedy(vector<int> & tareascandidatas, vector<int> & servidorescandidatos) {
    vector<pair<int,int>> seleccionados;

    sort(tareascandidatas.begin(), tareascandidatas.end());
    sort(servidorescandidatos.begin(), servidorescandidatos.end());

    int i = 0;
    int j = 0;
    while (i < tareascandidatas.size() && j < servidorescandidatos.size()) {
        if (tareascandidatas[i] <= servidorescandidatos[j]) { 
            seleccionados.push_back(make_pair(tareascandidatas[i], servidorescandidatos[j]));
            i++;
        }
        j++;
    }
    return seleccionados;
}

int main() {
    //vector<int> tareas = {4,6,9};
    //vector<int> servidores = {3,5,8};

    //vector<int> tareas = {16, 7, 8, 9, 10, 11};
    //vector<int> servidores = {10, 6, 18, 14, 5, 22};

    //vector<int> tareas = {12, 5, 8, 20, 7, 15};
    //vector<int> servidores = {10, 6, 18, 14, 5, 22};

    //vector<int> tareas = {40,60,90};
    //vector<int> servidores = {3,5,8};

    vector<int> tareas = {1,2,1};
    vector<int> servidores = {3,5,8};

    cout << "Tareas: ";
    for (int i = 0; i < tareas.size(); i++) {
        cout << tareas[i] << " ";
    }
    cout << endl << "Servidores: ";

    for (int i = 0; i < servidores.size(); i++) {
        cout << servidores[i] << " ";
    }
    cout << endl;

    vector<pair<int, int>> seleccionados = greedy(tareas, servidores);

    cout << "Número de asignaciones: " << seleccionados.size() << endl;
    cout << "Asignaciones (tarea, servidor)" << endl;

    for (int i = 0; i < seleccionados.size(); i++) {
        cout << "(" << seleccionados[i].first << ", " << seleccionados[i].second << ")" <<"\n";
    }

    return 0;
}
