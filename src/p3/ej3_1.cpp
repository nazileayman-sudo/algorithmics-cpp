#include <iostream>
#include <vector>
using namespace std;

// ---- CÓDIGO DE GEEKSFORGEEKS ------------------------------------------------------
// Merges two subarrays of arr[].
// First subarray is arr[left..mid]
// Second subarray is arr[mid+1..right]
void merge(vector<int>& arr, int left, int mid, int right){

    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temp vectors
    vector<int> L(n1), R(n2);

    // Copy data to temp vectors L[] and R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    // Merge the temp vectors back
    // into arr[left..right]
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of L[],
    // if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[],
    // if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// begin is for left index and end is right index
// of the sub-array of arr to be sorted
void mergeSort(vector<int>& arr, int left, int right){

    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}
// ------------------------------------------------------------------------------

vector<pair<int, int>> greedy(vector<int> & tareascandidatas, vector<int> & servidorescandidatos) {
    vector<pair<int,int>> seleccionados;

    mergeSort(tareascandidatas, 0, tareascandidatas.size() - 1);
    mergeSort(servidorescandidatos, 0, servidorescandidatos.size() - 1);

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