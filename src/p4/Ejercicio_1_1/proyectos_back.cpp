//
// Created by alejandra on 5/12/26.
//

#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
class Solucion {
    public:
    Solucion(int pm, vector<int> c, vector<int>b) {
        PM = pm;
        this->c = c;
        size = c.size();
        benef = b;
        X.resize(size);
        nodos_podados = 0;
        nodos_generados = 0;
    }
    void IniciaComp(int k){
       X[k] = -1; // valor NULO
    }
    void SigValComp(int k){
        X[k]++; // Siguiente valor del dominio. -1->0->1->2
    }
    bool TodosGenerados(int k) const{
        return X[k]==2; // END
    }
    bool Factible(int p_actual);

    //int Solucion::Decision(int k) const;
    //Obtener valor componente k, return X[k]
    void ProcesaSolucion() {
        float coste = 0.0, beneficio = 0.0;
        cout << "{";
        for (int i = 0; i < size; i++) {
            if (X[i] > 0) {
                cout << " " << (char)(i+'A');
                coste += c[i];
                beneficio += benef[i];
            }
        }
        cout << " }\tcoste: " << coste << " " << "beneficio: " << beneficio << endl;
    }
    // Representa el proceso que se realiza cuando se alcanza una solución.
    //Permite quedarnos con la mejor solución


    void imprimeNodos() {
        cout << endl << "Nodos podados: " << nodos_podados << endl;
        cout << "Nodos generados: " << nodos_generados << endl;
    }

    int getSize() {
        return size;
    }

    private:
        vector<int> X; // X, aka soluciones posibles
        int PM; // presupuesto maximo
        vector<int> c; // coste
        vector<int> benef; // beneficio
        int nodos_podados, nodos_generados;
        int size;
};

bool Solucion::Factible(int p_actual){
    //El coste (c) de los proyectos seleccionados no sobrepase el presupuesto (PM)
    float ps = 0.0;
    for (int k=0; k<=p_actual; k++) {
        ps += X[k]*c[k];
    }
    nodos_generados++;
    if (ps>PM) {
        nodos_podados++;
    }
    return (ps<=PM);
}


void seleccion_proyectos(Solucion &s, int k) {
    if (k == s.getSize()) {
        s.ProcesaSolucion();
    }
    else {
        s.IniciaComp(k); // a -1
        s.SigValComp(k); // lo ponemos a 0 (-1++)
        while (!s.TodosGenerados(k)) { // mientras no sea 2 (END)
            if (s.Factible(k)) { // si los costes hasta esa posición son menores que el presupuesto máximo.
                seleccion_proyectos(s, k+1);  //paso a calcular el siguiente hijo de esa rama
            }
           s.SigValComp(k); //cuando sale de generar todos los hijos, pasa al siguiente "estado". Si estaba en 0, a 1, si estaba en 1, acaba.
        }
    }
}


int main (int argc, char * argv[]) {
    vector<int> proyecto = {9,3,5};
    vector<int> benef = {11,5,6};


    //antes de pasarle el vector hay que ordenar
    int n = proyecto.size();

    cout << "Costes: ";
    for (int i = 0; i < n; i++) {
        cout << proyecto[i] << " ";
    }
    cout << endl << "Beneficios: ";
    for (int i = 0; i < n; i++) {
        cout << benef[i] << " ";
    }
    cout <<endl;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n-i; j++) {
            if (proyecto[j] < proyecto[j+1]) { //ordenacion por coste (el mayor coste primero)
                swap(benef[j], benef[j+1]);
                swap(proyecto[j], proyecto[j+1]);
            }
        }
    }

    Solucion S(8,proyecto, benef);
    seleccion_proyectos(S, 0);
    S.imprimeNodos();

}
