%5
%5 con numeros estandar
veces(_, [], 0).
veces(X, [Y|Lista], N):- X == Y, !, veces(X, Lista, N1), N is N1 + 1.
veces(X, [_|Lista], N):- veces(X, Lista, N).

vecesPeano(_, [], 0).
vecesPeano(X, [Y|Lista], N):- X == Y, !, vecesPeano(X, Lista, N1), N = s(N1).
vecesPeano(X, [_|Lista], N):- vecesPeano(X, Lista, N).


es_arbol(void).
es_arbol(arbol(_, Izq, Der)):- es_arbol(Izq), es_arbol(Der).

%En void, no hay ramas. 
ramas(void, sin_ramas).
ramas(arbol(Raiz, Izq, Der), RT):- 
    ramas(Izq, RamasIzq), ramas(Der, RamasDer), 
    filtrarVacias(RamasIzq, RamasDer, Ramas), anadirRaiz(Raiz, Ramas, RT), !.

%juntar y procesar hace un append, elimina las listas vacias y añade la raiz
filtrarVacias(sin_ramas, sin_ramas, sin_ramas).
filtrarVacias(sin_ramas, Der, Der).
filtrarVacias(Izq, sin_ramas, Izq).
filtrarVacias(Izq, Der, Juntas) :- append(Izq, Der, Juntas).

anadirRaiz(Raiz, sin_ramas, [[Raiz]]).
anadirRaiz(_, [], []).
anadirRaiz(Raiz, [R|Ramas], [[Raiz|R]|RamasConRaiz]):- anadirRaiz(Raiz, Ramas, RamasConRaiz).

sumaLista([], 0).
sumaLista([X|Xs], S):- sumaLista(Xs, S1), S is X + S1.

sumaLista2([], 0).
sumaLista2([X|Xs], S):- sumaLista2(Xs, S1), sumaPeano(X, S1, S).

sumaPeano(0, X, X).
sumaPeano(s(S1), S2, Sol):- sumaPeano(S1, s(S2), Sol).

longitud([], 0).
longitud([_|Xs], N) :- longitud(Xs, N1), N is N1 + 1.


longitudPeano([], 0).
longitudPeano([_|Xs], s(N1)) :- longitudPeano(Xs, N1).