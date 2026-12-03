%1
sin_ultimo([_], []).
sin_ultimo([X|R1], [X|R2]) :- sin_ultimo(R1, R2).

consecutivos(X, Y, [X,Y|_]).
consecutivos(X, Y, [_,A|B]) :- consecutivos(X, Y, [A|B]).

%2
sublista(S, L):- append(_, Resto, L), append(S, _, Resto).

%3
intercala(L1, [], L1).
intercala([], L2, L2).
intercala([L1|R1], [L2|R2], [L1, L2| Resto]) :- intercala(R1, R2, Resto).

%4 
elimina_repetidos([], []).
elimina_repetidos([X|Xs], Y) :- member(X, Xs), elimina_repetidos(Xs, Y).
elimina_repetidos([X|Xs], [X|Ys]) :- not(member(X, Xs)), elimina_repetidos(Xs, Ys).

%5
/* Una puta mierda este
palindromo([]).
palindromo([_]).
palindromo([X|Xs]):- reverse(Xs, [X|Resto]), palindromo(Resto).
*/
palindromo(X):- reverse(X, X).
 
%6
subconjunto([], _).
subconjunto([X|Xs], Y):- member(X, Y), subconjunto(Xs, Y).

%7
suma_lista([], 0).
suma_lista([X|Xs], N) :- suma_lista(Xs, N1), N is N1 + X.

%8
misma_longitud([],[]).
misma_longitud([_|R1], [_|R2]):- misma_longitud(R1, R2).

%9 PREGUNTAR POR QUE DEL DERECHO DA ERROR concatena3(A, B, C, [1,2]).
% Y DEL REVES DA ERROR  concatena3([1], [2,3], [4], L).
concatena3(X1, X2, X3, X4) :- append(X1, X2, Aux), append(Aux, X3, X4).

%10
rotarIzquierda([L|Ls], Aux):- append(Ls, [L], Aux).

%11
es_arbol(hoja).
es_arbol(nodo(Izq, _, Der)):- es_arbol(Izq), es_arbol(Der).
espejo(hoja, hoja).
espejo(nodo(Izq, X, Der), nodo(Der2, X, Izq2)):- espejo(Izq, Izq2), espejo(Der, Der2).

%12
esSimetrico(Arbol) :- espejo(Arbol, Arbol).

%13 
mas_a_la_izquierda(nodo(hoja, X, _), X).
mas_a_la_izquierda(nodo(Izq, _, _), X) :- mas_a_la_izquierda(Izq, X).

%14
todosIguales(hoja, _).
todosIguales(nodo(Izq, X, Der), X):- todosIguales(Izq, X), todosIguales(Der, X).

%15
catalogo([manzana-fruta, platano-fruta, zanahoria-verdura, leche-lacteo, queso-lacteo, pera-fruta]).

productos_de(Categoria, Productos):- catalogo(Catalogo), filtrarProductos(Catalogo, Categoria, Productos).
filtrarProductos([], _, []).
filtrarProductos([Producto-Categoria|Ps], Categoria, [Producto|Resto]) :- filtrarProductos(Ps, Categoria, Resto).
filtrarProductos([_ | Resto], Cat, RestoProd) :- filtrarProductos(Resto, Cat, RestoProd).



categorias_distintas(Cats):- catalogo(Catalogo), todasLasCategorias(Catalogo, Cats).
todasLasCategorias([], []).
todasLasCategorias([_-Categoria|Ps], Cats):- todasLasCategorias(Ps, Cats), member(Categoria, Cats).
todasLasCategorias([_-Categoria|Ps], [Categoria| Cats]):- todasLasCategorias(Ps, Cats), \+ member(Categoria, Cats).
/*
todasLasCategorias([], _).
todasLasCategorias([_-Categoria|Ps], Cats):- todasLasCategorias(Ps, Cats), member(Categoria, Cats). 
todasLasCategorias([_-Categoria|Ps], [Categoria| Cats]):- todasLasCategorias(Ps, [Categoria|Cats]). */