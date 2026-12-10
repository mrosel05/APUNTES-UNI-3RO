import socket
from datetime import datetime
import platform

# Definimos la IP y el puerto de escucha del servidor
HOST = '0.0.0.0'
PORT = 25001

# Creamos socket del servidor (tipo SOCK_DRAM --> UDP)
server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# Asociamos IP y puerto al socket
server.bind((HOST, PORT))
print(f"Servidor UDP escuchando en {HOST}:{PORT}")

data, adrr = server.recvfrom(1024)
opt = int(data.decode('utf-8'))
if opt == 1:
   info = "Fecha y hora: " + datetime.now().strftime("%Y-%m-%d %H:%M:%S")
elif opt == 2:
   info = "Hostname:" + platform.node()
elif opt == 3:
   info = "Sistema operativo:" + platform.freedesktop_os_release().get("PRETTY_NAME")
else:
   info = "Arquitectura:" + platform.machine()

server.sendto(info.encode('utf-8'), adrr)

# Cerramos socket
server.close()

