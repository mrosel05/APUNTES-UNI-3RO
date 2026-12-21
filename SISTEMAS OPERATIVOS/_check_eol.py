from pathlib import Path
for p in [Path("ficheros_p2/ejercicio3/conversion.c"), Path("ficheros_p5/disco.c"), Path("ficheros_p7s/Buffermod/buffermod.c"), Path("evContinua_CyS/ciclistas.c")]:
    b=p.read_bytes()
    print(p, "CRLF" if b"\r\n" in b else "LF", "BOM" if b.startswith(b"\xef\xbb\xbf") else "noBOM")
