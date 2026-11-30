import sys, os, time
BASE = r"D:\Users\mario\Documents\3 GRADO\APUNTES-UNI-3RO\INTELIGENCIA ARTIFICIAL\CONCURSO"
sys.path.insert(0, BASE)

import numpy as np
from PIL import Image, ImageDraw, ImageFont
import agente
from lago_monedas import MAPAS, crear_lago, dibujar

SALIDA = os.path.join(BASE, "demo.gif")
CELDA = 28
MARGEN = 26
FUENTE = None
for ruta in (r"C:\Windows\Fonts\arial.ttf", r"C:\Windows\Fonts\segoeui.ttf"):
    if os.path.exists(ruta):
        FUENTE = ImageFont.truetype(ruta, 13)
        break
if FUENTE is None:
    FUENTE = ImageFont.load_default()

COLORES = {
    "F": (222, 239, 255),
    "H": (70, 74, 82),
    "S": (140, 220, 150),
    "G": (255, 205, 90),
    "$": (255, 235, 120),
}

entorno = crear_lago(MAPAS[4], 2)          # Lago 5, semilla 2 (el más fiable)
t0 = time.time()
Q = agente.entrenar(entorno, 20000, semilla=0)
print(f"Entrenamiento: {time.time()-t0:.1f}s", flush=True)

mapa = [linea.split() for linea in dibujar(entorno).strip().splitlines()]
ancho = 12 * CELDA + 2 * MARGEN
alto = 12 * CELDA + 2 * MARGEN + 58


def frame(estado, paso, acumulada):
    img = Image.new("RGB", (ancho, alto), (250, 250, 252))
    d = ImageDraw.Draw(img)
    for f in range(12):
        for c in range(12):
            x = MARGEN + c * CELDA
            y = MARGEN + f * CELDA
            d.rectangle([x, y, x + CELDA - 2, y + CELDA - 2],
                        fill=COLORES[mapa[f][c]], outline=(255, 255, 255))
    pos = estado % 144
    f, c = divmod(pos, 12)
    x = MARGEN + c * CELDA + CELDA / 2
    y = MARGEN + f * CELDA + CELDA / 2
    r = CELDA * 0.34
    d.ellipse([x - r, y - r, x + r, y + r], fill=(220, 45, 55), outline=(255, 255, 255), width=2)
    moneda = "sí" if estado >= 144 else "no"
    d.text((MARGEN, 12 * CELDA + MARGEN + 6),
           f"Paso {paso:3d}   Recompensa acumulada: {acumulada:4.1f}   Moneda: {moneda}",
           fill=(30, 30, 35), font=FUENTE)
    d.text((MARGEN, 12 * CELDA + MARGEN + 26),
           "S salida   G meta   $ moneda   H agujero   punto rojo = agente",
           fill=(90, 90, 95), font=FUENTE)
    return img


for intento in range(10):
    estado, _ = entorno.reset()
    acumulada = 0.0
    frames = []
    for paso in range(300):
        frames.append(frame(estado, paso, acumulada))
        accion = int(np.argmax(Q[estado]))
        estado, r, terminado, truncado, _ = entorno.step(accion)
        acumulada += r
        if terminado or truncado:
            break
    frames.append(frame(estado, paso + 1, acumulada))
    if acumulada > 0:
        break
    print(f"Intento {intento+1}: recompensa 0, repito", flush=True)

frames[0].save(SALIDA, save_all=True, append_images=frames[1:],
               duration=180, loop=0, optimize=True)
print(f"GIF: {SALIDA}", flush=True)
print(f"Fotogramas: {len(frames)}  ·  duracion: {len(frames)*0.18:.1f}s", flush=True)
print(f"Recompensa final: {acumulada:.1f}", flush=True)
