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

    int getNodosGenerados() const { return nodos_generados; }
    int getNodosPodados() const { return nodos_podados; }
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
        //s.ProcesaSolucion();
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
int main(int argc, char * argv[]) {
    if (argc != 2){
        cerr << "./ej_bk tam" << endl;
        return -1;
    } else {
        int tam = stoi(argv[1]);
        vector<int> c, benef;
        
        // Usamos la misma semilla 42 para que los datos aleatorios
        // sean idénticos a los que generará el fichero de Branch & Bound
        srand(42); 
        for(int i = 0; i < tam; i++){
            c.push_back(rand() % tam);
            benef.push_back(rand() % tam);
        }
        
        int PM = rand() % tam; // Mismo presupuesto aleatorio base
        
        Solucion S_bk(PM, c, benef);
        int n = c.size();
        auto t0_bk = std::chrono::high_resolution_clock::now();
           for (int i = 0; i < n; i++) {
        for (int j = 0; j < n-i; j++) {
            if (c[j] < c[j+1]) { //ordenacion por coste (el mayor coste primero)
                swap(benef[j], benef[j+1]);
                swap(c[j], c[j+1]);
                }
            }
        }

        seleccion_proyectos(S_bk, 0); 
        auto tf_bk = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duracion_bk = tf_bk - t0_bk;


        int gen_bk = S_bk.getNodosGenerados();
        int pod_bk = S_bk.getNodosPodados();


        if (gen_bk <= 0) gen_bk = 1;
        if (pod_bk <= 0) pod_bk = 1;


        double t_bk = (duracion_bk.count() <= 0.0) ? 0.00001 : duracion_bk.count();

        cout << tam << " " << t_bk << " " << gen_bk << " " << pod_bk << endl;
    }
    return 0;
}
