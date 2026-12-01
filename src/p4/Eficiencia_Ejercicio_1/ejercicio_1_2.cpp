#include <chrono>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/*Implementar Branch & Bound para encontrar la selección de proyectos con máximo beneficio
sin pasarse del presupuesto. Se debe de definir claramente:
a. La representación del estado.

Sí, ya, ;__;. Ya veo, pero es que es igual que el el backtracking, ¿no?
Bueno, backtracking con algunas cositas más. Como las de la mochila
que has copiado por allí abajo

Hay que empezar por definir la representación del estado.
No porque tiene que tener las cotas

El nodo inicial (raiz) tiene un vector vacío con la cota superior siendo el máximo beneficio de las filas o de las columnas?
b. La función de coste.
c. Una cota superior del beneficio alcanzable desde un nodo
d. Una cota inferior inicial.
e. Mostrar la solución óptima, el número de nodos generados y podados, y la estrategia
de exploración utilizada*/


struct Proyecto {
    int num_orden;
    float coste;
    float beneficio;

    bool operator< ( const Proyecto & s) const {
        return beneficio/coste < s.beneficio/s.coste;
    }
};

float greedy01(int max_presupuesto, priority_queue<Proyecto> relacion) {
    //priority_queue<Proyecto> relacion;
    float beneficioT = 0.0;
    float costeT = 0.0;
    bool se_pasa = false;

    Proyecto p;
    /*for (int i = 0; i < c.size(); i++) {
        p.num_orden = i;
        p.coste = c[i];
        p.beneficio = benef[i];
        relacion.push(p);
    }*/

    while (!relacion.empty() && !se_pasa) {
        p = relacion.top();
        relacion.pop();
        se_pasa = p.coste + costeT > max_presupuesto;
        if (!se_pasa) {
            costeT += p.coste;
            beneficioT += p.beneficio;
        }
    }

    return beneficioT;
}

float greedyno01(int max_presupuesto, int pos_e, priority_queue<Proyecto> relacion) {

    /*priority_queue<Proyecto> relacion;
    int n = c.size();

    for (int i = pos_e; i < n; i++) {
        Proyecto p;
        p.beneficio = benef[i];
        p.coste = c[i];
        relacion.push(p);
    }*/

    int costeRestante = max_presupuesto;
    float benefAc = 0.0f;
    bool maxCoste = false;
    int contador = 0;

    while (!relacion.empty() && !maxCoste && costeRestante > 0) {
        Proyecto p = relacion.top();
        relacion.pop();
        if (contador < pos_e) {
            contador++;

        }
        else if (p.coste <= costeRestante) {
            benefAc += p.beneficio;
            costeRestante -= p.coste;
        }
        else {
            float fraccion = (float)costeRestante / p.coste;
            benefAc += fraccion * p.beneficio;
            maxCoste = true;
        }
    }

    return benefAc;
}

class Solucion {
public:
    Solucion(int pm, vector<int> c, vector<int>b) {
        PM = pm;
        this->c = c;
        size = c.size();
        benef = b;
        X.assign(size, -1);
        nodos_podados = 0;
        nodos_generados = 0;
        pos_e = -1;
        Estimador = CotaLocal();
        //cota_global = greedy01(PM, c, benef);
        beneficio_total = 0.0;
        inicializaRelacion();
    }

    void inicializaRelacion() {
        for (int i = 0; i < c.size(); i++) {
            Proyecto p;
            p.num_orden = i;
            p.beneficio = benef[i];
            p.coste = c[i];
            relacion.push(p);
        }
    }

    void IniciaComp(int k){
        X[k] = -1; // valor NULO
        pos_e = k;
    }
    void SigValComp(int k){
        X[k]++; // Siguiente valor del dominio. -1->0->1->2
        pos_e = k;
    }
    bool TodosGenerados(int k) const{
        return X[k]==2; // END
    }
    void SetComp(int k, int val) {
        X[k] = val;
        pos_e = k;
    }
    bool FactiblePorCoste();
    bool FactiblePorCotas();
    //int Solucion::Decision(int k) const;
    //Obtener valor componente k, return X[k]
    void ProcesaSolucion() {
        float coste = 0.0, beneficio = 0.0;
        cout << "{";
        for (int i = 0; i < X.size(); i++) {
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


    void imprimeNodos(int nodos_gen, int nodos_pod) {
        cout << endl << "Nodos podados: " << nodos_pod << endl;
        cout << "Nodos generados: " << nodos_gen << endl;
    }

    int getSize() {
        return size;
    }
    //BYB
    void PrimerValorComp(int k) {//¿IGUAL A INICIACOMP? Creo que sí, ;__;
        X[k] = -1;
        pos_e = k;
    }
    void ActualizaEstimador() {
        Estimador = CotaLocal();
    }
    float CotaLocal() const{
        float benefAc = 0.0;
        int costeRestante = PM;
        if (X.empty())
            return benefAc;
        // Parte exacta: decisiones ya tomadas
        for (int i = 0; i <= pos_e; i++) {
            if (X[i] == 1) {
                benefAc += benef[i];
                costeRestante -= c[i];
            }
        }
        // Recorrido lineal — ya están ordenados
        for (int i = pos_e+1; i < size; i++) {
            if (c[i] <= costeRestante) {
                benefAc += benef[i];
                costeRestante -= c[i];
            }
            else {
                benefAc += (float)costeRestante / c[i] * benef[i];
                break;
            }
        }
        return benefAc;
    }
    float CotaGlobal () {
        cota_global = greedy01(PM,relacion);
        return cota_global;
    }

    bool HayMasValores(int k) const { // igual que TodosGenerados
        return X[k]!=2; // END
    }

    float Evalua() { // calcula el beneficio
        float beneficio = 0.0;

        for (int i = 0; i <= pos_e; i++) {
            if (X[i] == 1) {
                beneficio += benef[i];
            }
        }
        beneficio_total = beneficio;
        return beneficio;
    }
    //TipoBase Comp(int k) const;
    int numComponentes() {
        int contador = 0;
        for (int i = 0; i < size; i++) {
            if (X[i] != -1) {
                contador++;
            }
        }
        return contador;
    }
    bool EsSolucion() const {
        return pos_e == size - 1;
    }
    void ActualizaSolucion() {
        /*La Cota Global se actualiza siempre que alcancemos una
        solución, H, (nodo hoja) con ganancia mejor*/
        float beneficio = Evalua();
        if (beneficio > cota_global) {
            cota_global = beneficio;
            beneficio_total = beneficio;
        }
    }
    bool operator<( const Solucion & s) const {
        return Estimador < s.Estimador;
    } //el estimador habrá que calcularlo ig? Asumo, ;__;

    float getPM() {
        return PM;
    }

    vector<int> getC() {
        return c;
    }

    vector<int> getBenef() {
        return benef;
    }
    float getBenefTotal() {
        return beneficio_total;
    }
    float getEstimador() {
        return Estimador;
    }

    int CompActual() {
        return pos_e;
    }
private:
    vector<int> X; // X, aka soluciones posibles
    float PM; // presupuesto maximo
    vector<int> c; // coste
    vector<int> benef; // beneficio
    int nodos_podados, nodos_generados;
    int size;
    //B&B
    float cota_global; //la cota
    float Estimador; // Valor del estimador para el nodo X
    int pos_e; // Posicion de la ultima decision en X
    float coste_total; // Coste total actual para el nodo
    float beneficio_total; // Beneficio total actual para el nodo
    priority_queue<Proyecto> relacion;

};

bool Solucion::FactiblePorCoste(){
    //El coste (c) de los proyectos seleccionados no sobrepase el presupuesto (PM)
    float ps = 0.0;
    for (int k=0; k< X.size(); k++) {  // solo hasta la última decisión tomada
        if (X[k] == 1)               // ignora valores NULO (-1)
            ps += c[k];
    }
    nodos_generados++;
    if (ps>PM) {
        nodos_podados++;
    }
    return (ps<=PM);
}
bool Solucion::FactiblePorCotas()  {
    //Podamos el nodo N siempre que CS(N)<=CI
    if (CotaLocal() >= cota_global) {
        return true;
    }

    nodos_podados++;
    return false;
}

Solucion branchNbound(int max_presupuesto, const vector<int> & c, const vector<int> & benef, int &nodos_generados, int &nodos_podados) {
    priority_queue<Solucion> cola;
    Solucion nodo_e(max_presupuesto, c, benef);
    Solucion mejor_sol(max_presupuesto, c, benef);

    int k;
    float cota_global = nodo_e.CotaGlobal();
    float ganancia_actual;
    cola.push(nodo_e);
    int nodos_gen = 0;
    int nodos_pod = 0;

    while (!cola.empty() && (cola.top().CotaLocal() >= cota_global)) { //mientras haya nodos y sean factibles (por cotas)
        nodos_gen++;
        nodo_e = cola.top(); //el nodo a evaluar (nodo_e) es el más prometedor (primero en beneficios en la priority queue)
        cola.pop();
        //k = nodo_e.CompActual(); //inicializamos k al dominio de x = -1 (restricciones explícitas -> dominio de x ={-1, 0, 1, 2}
        k = nodo_e.CompActual() + 1; //inicializamos k al dominio de x = -1 (restricciones explícitas -> dominio de x ={-1, 0, 1, 2}
                                    //sumamos 1 a k. k = 0;
        for (int val = 0; val < 2; val++) { //recorremos el dominio de k creando hijos para cada nodo (k=0, k=1) hasta que llegue a 2 (END)
            Solucion hijo = nodo_e; //hacemos una copia independiente para el hijo.
            hijo.SetComp(k, val); //establecemos en qué k estamos (0 o 1, es un hijo que ha tomado o no el proyecto)
            hijo.ActualizaEstimador(); //actualizamos la cota global
            nodos_gen++; //hemos generado un nodo (nodo hijo), actualizamos el contador de nodo

            if (!hijo.FactiblePorCoste() || !hijo.FactiblePorCotas() ){ //si no es factible por coste o por cotas, podamos.
              nodos_pod++;
            }
            else if (hijo.EsSolucion()) { //si es factible y X está lleno (ej. 0-1-1-0 para 4 proyectos), nodo hoja.
                ganancia_actual = hijo.Evalua(); //obtenemos el beneficio de esa solución
                if (ganancia_actual >= cota_global) { //si es mayor o igual a la cota global
                    cota_global = ganancia_actual; //actualizamos la solución: la cota global es igual a la ganancia (si era igual se queda así, si no es mayor)
                    mejor_sol = hijo; //la mejor solucion es este nodo hijo.
                }
            } 
            else { //si no es solucion pero es factible -> nodo intermedio. Lo añadimos a la cola
                cola.push(hijo);
            }
        }
      }
    nodos_podados = nodos_pod;
    nodos_generados = nodos_gen;
    return mejor_sol;
}

int main(int argc, char * argv[]) {
    if (argc != 2){
        cerr << "./ej_bb tam" << endl;
        return -1;
    } else {
        int tam = stoi(argv[1]);
        vector<int> c, benef;
        
        // Misma semilla 42 -> Genera los mismos proyectos exactos que Backtracking
        srand(42); 
        for(int i = 0; i < tam; i++){
            c.push_back(rand() % tam);
            benef.push_back(rand() % tam);
        }
        
        int PM = rand() % tam; // Mismo presupuesto exacto
        int n = c.size();
        int gen_bb = 0, pod_bb = 0;

        auto t0_bb = std::chrono::high_resolution_clock::now();
        
        // Ordenación obligatoria por ratios para Branch & Bound
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                float ratio_j = (c[j] == 0) ? benef[j] : (float)benef[j] / c[j];
                float ratio_j1 = (c[j+1] == 0) ? benef[j+1] : (float)benef[j+1] / c[j+1];
                if (ratio_j < ratio_j1) {
                    swap(benef[j], benef[j+1]);
                    swap(c[j], c[j+1]);
                }
            }
        }

        Solucion S_bb = branchNbound(PM, c, benef, gen_bb, pod_bb);
        auto tf_bb = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duracion_bb = tf_bb - t0_bb;

        // Control anti log(0) para Gnuplot
        if (gen_bb <= 0) gen_bb = 1;
        if (pod_bb <= 0) pod_bb = 1;
        double t_bb = (duracion_bb.count() <= 0.0) ? 0.00001 : duracion_bb.count();

        // Salida limpia para Branch & Bound: n | tiempo | generados | podados
        cout << tam << " " << t_bb << " " << gen_bb << " " << pod_bb << endl;
    }
    return 0;
}

