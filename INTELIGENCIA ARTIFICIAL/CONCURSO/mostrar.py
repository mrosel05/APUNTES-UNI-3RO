import sys, time
BASE = r"D:\Users\mario\Documents\3 GRADO\APUNTES-UNI-3RO\INTELIGENCIA ARTIFICIAL\CONCURSO"
sys.path.insert(0, BASE)

import numpy as np
import agente
from lago_monedas import MAPAS, crear_lago, dibujar


def pintar(): 
    filas = [linea.split() for linea in dibujar(entorno).strip().splitlines()]
    f, c = divmod(estado % 144, 12)
    filas[f][c] = "@"                       # @ = donde está el agente
    print()
    print("\n".join(" ".join(fila) for fila in filas))
    print(f"paso {paso:3d}   recompensa {acumulada:4.1f}   moneda: "
            f"{'sí' if estado >= 144 else 'no'}")
    time.sleep(0.15)  



entorno = crear_lago(MAPAS[4], 2)          # Lago 5, semilla 2
Q = agente.entrenar(entorno, 20000, semilla=0)

print("=== EMPIEZA LA PARTIDA: graba la pantalla desde aquí ===", flush=True)
time.sleep(5)
estado, _ = entorno.reset()
acumulada = 0.0

for paso in range(300):     
    pintar()       
    accion = int(np.argmax(Q[estado]))
    estado, r, terminado, truncado, _ = entorno.step(accion)
    acumulada += r
    if terminado or truncado:
        break

pintar()
print(f"FIN · recompensa final {acumulada:.1f}", flush=True)
