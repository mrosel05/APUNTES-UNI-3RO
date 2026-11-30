#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include "Digrafo.h"
using namespace std;
/*
 Xiang Lin - X8032758P
 Mario Rosell García - 01673687T
 */


 /* [3 puntos]
 Explicacion detallada de como y por que vas a resolver el problema
 utilizando grafos (tipo de grafo, que son los vertices y las aristas, algoritmo utilizado etc.)

 Para resolver el problema vamos a moldearlo como un grafo dirigido y sobre este grafo vamos a hacer
 una ordenación topologica para que nos de el orden que tenemos que seguir en las inecuaciones. 
 Una vez conseguido el orden, simplemente damos un valor inicial cualquiera al primer elemento del orden y
 seguimos dicho orden mientras aumentamos el valor del valor inicial para conseguir el resto de valores.
  */


  /* [5 puntos]
   Completa y comenta el codigo para resolver el problema.
  */
// Ordenacion topologica con in-degrees y colas
class Inecuaciones {
public: 
    Inecuaciones(Digrafo const& dg, vector<int> & in): V(dg.V()) {
        queue<int> q1; // Cola para procesar el orden parcialmente
        for (int i = 0; i < V; i++) {
            if (in[i] == 0) q1.push(i); // Variables que no dependen de ninguna inecuacion
        }
        while (!q1.empty()) {
            int v = q1.front(); q1.pop();

            q2.push(v);
            for (int w : dg.ady(v)) {
                if (--in[w] == 0) q1.push(w); // Variables dependientes
            }
        }
    }

    queue<int> ordenTopologico() {
        return q2;
    }

private:
    int V; // Numero de variables del sistema
    queue<int> q2; // Orden topologico
};


void resuelveCaso() {
    int N, M, e1, e2;

    cin >> N >> M;
    Digrafo dg(N);
    vector<int> in(N, 0);
  
    while (M--) {
        cin >> e1 >> e2;
        dg.ponArista(e1 - 1, e2 - 1);
        in[e2 - 1]++;
    }

    Inecuaciones i(dg, in);
    queue<int> q2 = i.ordenTopologico();
    if (q2.size() != N) cout << "NO\n";
    else {
        vector<int> valores(N);

        int val = 1;
        while (!q2.empty()) {
            int v = q2.front(); q2.pop();

            valores[v] = val++; // Asignamos valor y aumentamos para la siguiente variable
        }
        cout << "SI";
        for (int n : valores) cout << ' ' << n;
        cout << '\n';
    }
}

/* [2 puntos]
 Analiza y justifica el coste en el caso peor de resuelveCaso

 El coste del algoritmo es O(V + E) con V = N (numero de variables) y E = numero de de inecuaciones, pues para
 contar los in-degrees recorremos el numero de variables y, para hacer la ordenación, para cada variable recorremos todas sus inecuaciones.
*/

int main() {
    int casos;
    cin >> casos;
    while (casos--) {
        resuelveCaso();
    }
    return 0;

}
