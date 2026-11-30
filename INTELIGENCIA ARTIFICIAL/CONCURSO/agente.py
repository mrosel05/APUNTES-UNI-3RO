import numpy as np

def entrenar(entorno, episodios, semilla=0):
    rng = np.random.default_rng(semilla)
    entorno.reset(seed=semilla)

    nS, nA = entorno.observation_space.n, entorno.action_space.n
    gamma, penalizacion_agujero = 0.993, -2.0 

    Q = np.zeros((nS, nA))
    visitas = np.zeros((nS, nA), dtype=np.int32)

    N = np.zeros((nS, nA, nS), dtype=np.int32)
    Rsum = np.zeros((nS, nA))
    terminal = np.zeros((nS, nA, nS), dtype=bool)
    pares = set()

    def alpha(s, a):
        return max(0.02, 1.0 / (1.0 + 0.02 * visitas[s, a]))

    def actualizar(s, a, rin, s2, fin):
        visitas[s, a] += 1
        objetivo = rin if fin else rin + gamma * np.max(Q[s2])
        Q[s, a] += alpha(s, a) * (objetivo - Q[s, a])
        N[s, a, s2] += 1
        Rsum[s, a] += rin
        terminal[s, a, s2] = fin
        pares.add((s, a))

    for ep in range(episodios):
        epsilon = max(0.1, 1.0 * (0.9997 ** ep))
        estado, _ = entorno.reset()
        trayectoria = []
        fin = False

        while not fin:
            if rng.random() < epsilon:
                accion = int(rng.integers(nA))
            else:
                accion = int(rng.choice(np.flatnonzero(Q[estado] == np.max(Q[estado]))))
        
            estado2, r, terminado, truncado, _ = entorno.step(accion)
            if terminado and r == 0: r = penalizacion_agujero

            fin = terminado or truncado
            trayectoria.append((estado, accion, r, estado2, fin))
            estado = estado2

        for s, a, rin, s2, fin in reversed(trayectoria):
            actualizar(s, a, rin, s2, fin)


        if ep % 20 == 0:
            for s, a in pares:
                n = N[s, a].sum()
                if n == 0:
                    continue
                rbar = Rsum[s, a] / n
                objetivo = 0.0
                for s2 in np.flatnonzero(N[s, a]):
                    v = rbar if terminal[s, a, s2] else rbar + gamma * np.max(Q[s2])
                    objetivo += (N[s, a, s2] / n) * v
                Q[s, a] += alpha(s, a) * (objetivo - Q[s, a])

    for _ in range(200):
        delta = 0.0
        for s, a in pares:
            n = N[s, a].sum()
            if n == 0:
                continue
            rbar = Rsum[s, a] / n
            objetivo = 0.0
            for s2 in np.flatnonzero(N[s, a]):
                v = rbar if terminal[s, a, s2] else rbar + gamma * np.max(Q[s2])
                objetivo += (N[s, a, s2] / n) * v
            delta = max(delta, abs(objetivo - Q[s, a]))
            Q[s, a] = objetivo
        if delta < 1e-4:
            break

    return Q
