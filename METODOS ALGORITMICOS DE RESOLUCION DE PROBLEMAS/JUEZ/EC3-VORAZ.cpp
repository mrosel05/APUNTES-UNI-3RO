// Xiang Lin y Mario Rosell García
// X8032758P y 01673687T


#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;


//EXPLICACION DE LA ESTRATEGIA VORAZ [1 punto]
/*
Para maximizar la suma de la diferencia de puntos en los partidos vamos a 
restar los puntos del partido con mayor puntación de los broncos con el de menor puntuación del rival 
e iremos restando sucesivamente los puntos de los broncos de manera decreciente con los de los rivales 
de manera creciente. 
Añadiremos al contador la diferencia de puntos, siempre que los broncos ganen.
A partir del punto en el que empaten o pierdan, ya siempre van a empatar o perder porque las puntuaciones
de los broncos son decrecientes y las de los rivales crecientes. 

Esto se hace porque las partidas en las que perdemos no nos descuentan puntos, y por ello solo 
nos importan las partidas en las que ganan los broncos. 
Debido a esto, vamos a querer que las partidas con más puntos de los broncos estén con las de menos
puntos de los rivales para que la diferencia de puntos sea mayor. 
*/


bool casoDePrueba() {
    int N;
    cin >> N;  // numero de partidos

    if (N == 0) {
        return false;
    }

    // leemos los puntos de los rivales
    vector<int> rivales(N);
    for (int i = 0; i < N; ++i) {
        cin >> rivales[i];
    }

    // leemos los puntos de los Broncos
    vector<int> broncos(N);
    for (int i = 0; i < N; ++i) {
        cin >> broncos[i];
    }

    int exito = 0;

    //IMPLEMENTAR LA ESTRATEGIA Y CALCULAR EL MAYOR EXITO [3 puntos]

    //ANALISIS JUSTIFICADO DEL COSTE [1 punto]
    /*
    El coste esta en el orden de O(n* logn), siendo n el número de partidos pronosticados. 
    El coste proviene de la ordenación de los dos vectores de tamaño n. Posteriormente se recorren, 
    lo cual tiene un coste lineal, siendo asi el costo total de O(n + n*logn) y por ello O(n*logn).
    */

    sort(rivales.begin(), rivales.end()); //Ordenación de los dos vectores
    sort(broncos.begin(), broncos.end());


    int b = broncos.size() - 1, r = 0; 
    while (r < rivales.size()) {  //recorrido de ambas listas
        if (broncos[b] <= rivales[r]) break; //Si los broncos pierden, ya pierden siempre.
        exito += broncos[b] - rivales[r]; //En otro caso (los broncos ganan), sumamos la diferencia.
        b--; r++; //avanzamos. 
    }

    cout << exito << "\n";

    return true;
}

int main() {
    while (casoDePrueba());
    return 0;
}

//DEMOSTRACION DE LA OPTIMALIDAD DE LA ESTRATEGIA USANDO REDUCCION DE DIFERENCIAS [5 puntos]
//PUEDES ESCRIBIRLO Y ENTREGARLO EN PAPEL SI LO PREFIERES
// Lo entregamos en papel