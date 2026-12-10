--1 
ej1 = [(2^i-1, 2*(2^i-1))| i <- [0..]]

--2 Tipo de la funcion. 


--4
--a
sublista xs ys = sublistaAux xs ys False


sublistaAux [] _ _ = True
sublistaAux _ [] _ = False
sublistaAux (x:xs) (y:ys) b 
    | b = x == y && sublistaAux xs ys b
    | otherwise = sublistaAux xs ys (x == y)

--b
maxterna xs 
    | (length xs >= 3) = maxternaAux act act 0 0 xs
    | otherwise = error "Demasiado corta"
    where act = sum(take 3 xs)
 
maxternaAux act max posActual posMax xs 
    | nuevaPosActual + 2 >= length xs = (posMax, posMax + 1, posMax + 2)
    | nuevoAct > max = maxternaAux nuevoAct nuevoAct nuevaPosActual nuevaPosActual xs
    | otherwise = maxternaAux nuevoAct max nuevaPosActual posMax xs
    where 
        nuevoAct = act - (xs !! posActual) + (xs !! (posActual + 3))
        nuevaPosActual = posActual + 1
        
        