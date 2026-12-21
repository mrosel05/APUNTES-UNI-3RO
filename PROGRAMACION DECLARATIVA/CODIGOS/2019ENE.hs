import Data.Char
import Data.List
import Data.Bifoldable (bifoldl')
import Language.Haskell.TH.Syntax (memcmp)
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

ordenar [] = []
ordenar [a] = [a]
ordenar (x:xs) = (ordenar izq) ++ [x] ++ (ordenar der)
    where (izq, der) = particionar x xs [] []

particionar :: Ord a => a -> [a] -> [a] -> [a] -> ([a], [a])
particionar _ [] iz der = (iz, der)
particionar elem (x:xs) iz der 
    | elem < x = particionar elem xs iz (x:der)
    | otherwise = particionar elem xs (x:iz) der



-- letterFrequencies xs = frecAux xs []

-- frecAux [] frecs = frecs
-- frecAux (x:xs) frecs = frecAux nuevaLista nuevaFrecs
--     where 
--         nuevaLista = filter (\y -> x /= y) xs
--         nuevaFrecs = frecs ++ [(x, 1 + (length xs) - (length nuevaLista))]

count :: (Num t1, Eq t2) => t2 -> [t2] -> t1
count _ [] = 0
count elem (x:xs) 
    | elem == x = 1 + count elem xs
    | otherwise = count elem xs

letterFrequencies :: Num b => [Char] -> [(Char, b)]
letterFrequencies xs = [(x, count x xs)| x <- ['a'..'z'], isLower x, (count x xs) > 0]
frecuenciaLetras xs = [(x, count x xs)| x<-nub xs, isLower x, count x xs > 0] 

f p1 a p2 b = [[x,y] | x <- [1..a], p1 x, y <- [x+1..b], p2 y]


data Rac = F Int Int deriving Show

simplifica (F a b) 
    | b == 0 = error "No se puede dividir por 0"
    | b < 0 = F (negate a') (negate b')
    | otherwise = F a' b' 
    where 
        a' = div a mcd 
        b' = div b mcd
        mcd = gcd a b

suma (F a1 b1) (F a2 b2) = simplifica (F (a1' + a2') mcm)
    where 
        mcm = lcm b1 b2
        a1' = (div mcm b1) * a1
        a2' = (div mcm b2) * a2

multiplicacion (F a1 b1) (F a2 b2) = simplifica (F (a1*a2) (b1*b2))

absoluto rac
    | a' < 0 = F (negate a') b'
    | otherwise = F a' b' 
    where 
        (F a' b') = simplifica rac

instance Eq Rac where
    (==) :: Rac -> Rac -> Bool
    (F a1 b1) == (F a2 b2) = a1 * b2 == b1 * a2

-- instance Num Rac where 
--     (+) = suma
--     (*) = multiplicacion
--     abs = absoluto
--     fromInteger x = F (fromInteger x) 1
--     signum (F a b) = F (signum a') 1 where F a' _ = simplifica(F a b)



parteLista xs = [parteEnDos x xs [] | x <- [1..(length xs) - 1]]

--Parte en dos listas, siendo x el tamaño de la de la izquierda.
parteEnDos tam (x:xs) izq 
    | tam > 0 = parteEnDos (tam - 1) xs (x:izq)
    | otherwise = (reverse izq, (x:xs))


ordAux ordenada [] = ordenada
ordAux ordenada (x:xs) = ordAux nuevaOrd xs
    where nuevaOrd = insercion [] ordenada x

insercion ini [] elem = reverse (elem:ini)
insercion ini (f:fin) elem
    | elem <= f = (reverse ini) ++ (elem:f:fin)
    | otherwise = insercion (f:ini) fin elem


agruparConsecutivos xs = agAux xs []

agAux [] acc = reverse acc
agAux (x:xs) acc = agAux nuevaLista nuevoAcc
    where (nuevaLista, nuevoAcc) = procRepetidos x xs ([x]:acc)

procRepetidos _ [] acc = ([], acc)
procRepetidos x (y:ys) (a:acc) 
    | x == y = procRepetidos x ys ((y:a):acc)
    | otherwise = ((y:ys), (a:acc))

    

        