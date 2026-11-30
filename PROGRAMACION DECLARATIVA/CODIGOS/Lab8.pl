progenitor(tom, bob).
progenitor(tom, liz).
progenitor(bob, ann).
progenitor(bob, pat).
progenitor(pat, jim).
progenitor(ann, sue). %añadido
progenitor(liz, mary).
hombre(tom).
hombre(bob).
hombre(jim).
mujer(liz).
mujer(ann).
mujer(pat).
mujer(sue). %añadido
mujer(mary).
padre(X,Y):- progenitor(X,Y), hombre(X).
madre(X,Y):- progenitor(X,Y), mujer(X).
abuelo(X,Z):- padre(X,Y), progenitor(Y,Z).
ancestro(X,Y):- progenitor(X,Y).
ancestro(X,Y):- progenitor(X,Z), ancestro(Z,Y).
mismoProgenitor(X, Y):- progenitor(P, X), progenitor(P, Y), X \= Y.
hermano(X, Y):- mismoProgenitor(X, Y), hombre(X).
hermana(X, Y):- mismoProgenitor(X, Y), mujer(X).
tio(X, Y):- progenitor(P, Y), hermano(X, P).
primo(X, Y):- progenitor(P1, X), progenitor(P2, Y), mismoProgenitor(P1, P2).




%Ejercicio 2
actua(banderas, matrix).
actua(penelope, matrix).
actua(tosar, titanic).
actua(torrente, jurasicWorld).
actua(pardo, matrix).
director(almenabar, matrix).
director(almodovar, titanic).
director(spielberg, jurasicWorld).

colaboraron(X, Y):- ((actua(X, Z), actua(Y, Z)) ; 
                    (actua(X, Z), director(Y, Z));
                    (director(X, Z), actua(Y, Z))) , X \= Y.


/*
UNIFICACION. PARTE C. 
a)f(X, 2) = f(1, Y). Si f(1, 2)
b)f(X, X) = f(1, 2). No. X tiene dos valores. 
c)g(X, f(X)) = g(a, f(a)). Si g(a, f(a))
d)fecha(D, M, 2024) = fecha(15, marzo, A). Si fecha(15, marzo, 2024)
e)f(X, Y) = f(Y, X). Si f(X, X)
*/

foo(a, b).
foo(X, X).
bar(f(Y), Y).

/*
a)?- foo(a, b). True
b)?- foo(a, a). True
c)?- foo(X, Y), X = Y. X = Y 
d)?- bar(f(3), Z). Z = 3
e)?- bar(f(f(W)), W). W = f(W)
*/

%Ejercicio 9
color(rojo).
color(verde).
color(azul).
par(X, Y) :- color(X), color(Y), X \= Y.

%Ejercicio 11
diferentesColor(X, Y, Z) :- color(X), color(Y), color(Z), X \= Y, Y \= Z, X \= Z.


% PARTE E: Escribir y leer. 
infoAbuelo(A) :- abuelo(A, N), write(A), write(' es abuelo de '), write(N), nl.

hijosDe :- write('Nombre de la persona: '), read(P), progenitor(P, H), write(H), nl.


