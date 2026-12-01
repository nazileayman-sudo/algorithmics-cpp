//
// Created by maria on 25/03/2026.
//
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>

using namespace std;

int fuerzaBruta(vector<int> & v) {
    int num_inversiones = 0; //para contar el num inversiones
    for (int i = 0; i < v.size() -1; i++) {
        //recorre el vector

        // 6 5 4 3 2 1     // i->6
        // 5 2 3 6 1 4
        // 4 2 3 6 1 5     v[i] = 4     v[j] =5     menor_num = v[j] if v[j] < menor_num menor_num = v[j]
        for (int j = v.size() - 1; j > i; j--) {
            if (v[i]>v[j]) {
                num_inversiones++;
            }
        }
    }
    return num_inversiones;
}

void merge(vector<int> & v, int ini, int fin, int & num_inv) {
    if(fin - ini > 0){
        vector<int> aux;
        int i = ini;
        int mitad = (ini+fin)/2;
        int j = mitad+1;
        int c = ini;
        bool cambio = false; // ha habido una inv
        
        while (i <= mitad && j <= fin) {
            if (v[i] > v[j]) { 
                aux.push_back(v[j]);
                c++;
                j++;
                // inv += las que quedan en el lado i
                num_inv += mitad - i + 1;
                cambio = true;
            } else { // v[i] < v[j]     // 1 2 3     i->1; j->3 // no inv
                aux.push_back(v[i]);
                i++; 
                c++;
            }
        }

        // Cogemos el final del que falte por meter
        while (i <= mitad){
            aux.push_back(v[i]);
            i++; 
            c++;
        }
        while (j <= fin){  // Aquí no contamos invs porque no hay (sigue al final del vector)
            aux.push_back(v[j]);
            c++;
            j++;
        }
        
        c = 0;
        for (int i = ini; i < fin+1 && cambio; i++) {
            v[i] = aux[c]; // copiamos todo para que se quede ordenado
            c++;
        }
    }
    
}
int divideyvenceras(vector<int> & v, int inicio, int fin) {
    int num_inversiones = 0;

    if (fin - inicio < 1) { 
        return num_inversiones;
    } else {
        int mitad = (fin+inicio)/2;

        num_inversiones += divideyvenceras(v, inicio, mitad); //parte izquierda
        num_inversiones += divideyvenceras(v, mitad+1, fin); //parte derecha

        merge(v, inicio, fin, num_inversiones);
    }

    return num_inversiones;
}

int main(int argc, char const *argv[]) {
    //vector<int> v = {6,4,5};
    //vector<int> v = {6,5,4,3,2,6};

    //vector<int> v = {1,5,7,6,9,3};
    //vector<int> v = {2,3,9,7,4,6};
    //vector<int> v = {2,9,7,4,1,8};
    //vector<int> v = {6,2,1};

    
    if (argc != 2){
        cerr << "./ej tam" << endl;
        return -1;
    } else {
        int tam = stoi(argv[1]);
        vector<int> v;
        srand(42);
        for(int i= 0; i < tam; i++){
            v.push_back(rand()%tam);
        }

        std::chrono::high_resolution_clock::time_point t0, tf;
	    std::chrono::duration<double> duracion;

        t0= std::chrono::high_resolution_clock::now(); // Cogemos el tiempo en que comienza la ejecuciÛn del algoritmo
        //fuerzaBruta(v); 
        divideyvenceras(v,0,tam);
        tf= std::chrono::high_resolution_clock::now(); // Cogemos el tiempo en que finaliza la ejecuciÛn del algoritmo
        
        duracion = std::chrono::duration_cast<std::chrono::duration<double>>(tf - t0);
        cout << tam << " " << duracion.count() << endl;

        return 0;
    }
    
    //cout << "Fuerza bruta: " << fuerzaBruta(v) << endl;
    //cout << "DyV: " << divideyvenceras(v, 0, v.size()-1) << endl;

    return 0;
}
