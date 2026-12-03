import socket

# Definimos la IP y el puerto de escucha del servidor
HOST = '0.0.0.0'
PORT = 25001

# Creamos socket del servidor (tipo SOCK_DRAM --> UDP)
server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# Asociamos IP y puerto al socket
server.bind((HOST, PORT))
print(f"Servidor UDP escuchando en {HOST}:{PORT}")

while True:
   # Recibimos datos del cliente (formato bytes)
   data, addr = server.recvfrom(1024)

   # Convertimos de formato bytes a cadena de texto e imprimimos
   message = data.decode('utf-8')
   print(f"Mensaje de {addr}: {message}")

   # Devolvemos mensaje de eco al cliente
   server.sendto(f"Eco: {message}".encode('utf-8'), addr)

# Cerramos socket
server.close()

