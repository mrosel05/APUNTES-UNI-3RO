%5
ordenada([]).
ordenada([_]).
ordenada([X, Y| Resto]) :- X < Y, ordenada([Y|Resto]).

max_aparece([], ninguno).
max_aparece([X], X).
max_aparece([X|Xs], Y) :- ordenada([X|Xs]), max_aparece(Xs, X, )

filter([], [], _).
filter([X|Xs], Filtrado, X) :- filter(Xs, Filtrado, X). 
filter([X|Xs], [X|Filtrado], Y) :- X\==Y, filter(Xs, Filtrado, Y).
